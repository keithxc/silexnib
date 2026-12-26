{ self }:
{ config, lib, pkgs, ... }:

let
  cfg = config.services.silex;
  system = pkgs.stdenv.hostPlatform.system;
  primaryUser = lib.attrByPath [ "system" "primaryUser" ] null config;
  appBinary = "/Applications/Nix Apps/Silex.app/Contents/MacOS/silex";
  wrappedBinary = "/Applications/Nix Apps/Silex.app/Contents/MacOS/.silex-wrapped";
  storeWrappedBinary = "${cfg.package}/Applications/Silex.app/Contents/MacOS/.silex-wrapped";
  storeBinary = "${cfg.package}/Applications/Silex.app/Contents/MacOS/silex";
  agentLabel = "org.nixos.silex";
  agentEnabled = cfg.startAtLogin && cfg.backgroundRun != false;

  lsregisterCleanup = pkgs.writeShellScript "silex-lsregister-clean" ''
    lsreg="/System/Library/Frameworks/CoreServices.framework/Frameworks/LaunchServices.framework/Support/lsregister"
    app="/Applications/Nix Apps/Silex.app"
    [ -x "$lsreg" ] && [ -d "$app" ] || exit 0
    "$lsreg" -dump 2>/dev/null | /usr/bin/awk '
      /^--------------------------------------------------------------------------------/ {
        if (hit && path != "") print path
        path = ""; hit = 0
      }
      /^path:/ {
        sub(/^path:[ \t]+/, "")
        sub(/ \(0x[0-9a-fA-F]+\)$/, "")
        path = $0
      }
      /identifier:.*com\.keithxc\.silex$/ { hit = 1 }
      END { if (hit && path != "") print path }
    ' | /usr/bin/sort -u | while IFS= read -r p; do
      case "$p" in
        /nix/store/*-silex-*/Applications/Silex.app)
          "$lsreg" -u "$p" >/dev/null 2>&1 || true
          ;;
      esac
    done
    "$lsreg" -f "$app" >/dev/null 2>&1 || true
  '';

  peerSubmodule = lib.types.submodule {
    options = {
      deviceId = lib.mkOption { type = lib.types.str; default = ""; };
      name = lib.mkOption { type = lib.types.str; default = ""; };
      platform = lib.mkOption { type = lib.types.str; default = "desktop"; };
      fingerprint = lib.mkOption { type = lib.types.str; };
      addresses = lib.mkOption { type = lib.types.listOf lib.types.str; default = [ ]; };
    };
  };

  vaultSubmodule = lib.types.submodule {
    options = {
      vaultId = lib.mkOption { type = lib.types.str; description = "Shared vault sync ID across devices."; };
      path = lib.mkOption { type = lib.types.str; description = "Local vault folder path on this host."; };
      peers = lib.mkOption { type = lib.types.listOf peerSubmodule; default = [ ]; };
    };
  };

  renderPeer = p: { inherit (p) deviceId name platform fingerprint addresses; };
  renderVault = v: {
    inherit (v) vaultId path;
    peers = map renderPeer v.peers;
  };

  managedAttrs =
    {
      backgroundRun = cfg.backgroundRun;
      startAtLogin = cfg.startAtLogin;
      listenPort = cfg.listenPort;
      lanDiscovery = cfg.lanDiscovery;
    }
    // lib.optionalAttrs (cfg.defaultVaultsRoot != null) { defaultVaultsRoot = cfg.defaultVaultsRoot; }
    // lib.optionalAttrs (cfg.deviceName != null) { deviceName = cfg.deviceName; }
    // lib.optionalAttrs (cfg.identityCertFile != null) { identityCertFile = cfg.identityCertFile; }
    // lib.optionalAttrs (cfg.identityKeyFile != null) { identityKeyFile = cfg.identityKeyFile; }
    // lib.optionalAttrs (cfg.vaults != [ ]) { vaults = map renderVault cfg.vaults; };
in
{
  options.services.silex = {
    enable = lib.mkEnableOption "Silex macOS app bundle, declarative managed config, and LaunchAgent background sync";
    package = lib.mkOption { type = lib.types.package; default = self.packages.${system}.default; };
    backgroundRun = lib.mkOption { type = lib.types.enum [ "auto" true false ]; default = "auto"; };
    startAtLogin = lib.mkOption { type = lib.types.bool; default = true; };
    listenPort = lib.mkOption { type = lib.types.port; default = 48995; };
    lanDiscovery = lib.mkOption { type = lib.types.bool; default = true; };
    defaultVaultsRoot = lib.mkOption { type = lib.types.nullOr lib.types.str; default = null; };
    deviceName = lib.mkOption { type = lib.types.nullOr lib.types.str; default = null; };
    identityCertFile = lib.mkOption { type = lib.types.nullOr lib.types.str; default = null; };
    identityKeyFile = lib.mkOption { type = lib.types.nullOr lib.types.str; default = null; };
    vaults = lib.mkOption {
      type = lib.types.listOf vaultSubmodule;
      default = [ ];
      description = "Declaratively bound vaults and their per-vault sync circle peers (each host excludes itself automatically).";
    };
  };

  config = lib.mkIf cfg.enable {
    environment.systemPackages = [ cfg.package ];

    environment.etc."silex/managed.json".text = builtins.toJSON managedAttrs;

    launchd.user.agents.silex = lib.mkIf agentEnabled {
      serviceConfig = {
        ProgramArguments = [
          appBinary
          "--background-if-enabled"
        ];
        EnvironmentVariables = {
          # Pin Nix store path in plist so every Silex upgrade changes the plist,
          # forcing nix-darwin to unload + load the LaunchAgent AFTER updating
          # /Applications/Nix Apps/Silex.app. This refreshes macOS BTM/LWCR cdhash
          # constraints and prevents post-reboot SIGKILL Launch Constraint Violations.
          SILEX_PACKAGE = "${cfg.package}";
        };
        RunAtLoad = true;
        KeepAlive = { SuccessfulExit = false; };
        LimitLoadToSessionType = "Aqua";
        ProcessType = "Background";
      };
    };

    # Gracefully stop stale Silex.app instances running from an older Nix store
    # generation (e.g. GUI sessions started outside launchd that launchctl unload
    # does not reach), then kickstart the LaunchAgent if enabled.
    # Wrapped in a subshell so early exit never aborts /run/current-system update.
    system.activationScripts.postActivation.text = lib.mkIf (primaryUser != null) (lib.mkAfter ''
      (
        set -u
        user=${lib.escapeShellArg primaryUser}
        uid=$(/usr/bin/id -u "$user" 2>/dev/null || echo "")
        [ -n "$uid" ] || exit 0
        if ! /bin/launchctl print "gui/$uid" >/dev/null 2>&1; then
          exit 0
        fi

        app_bin=${lib.escapeShellArg appBinary}
        wrapped_bin=${lib.escapeShellArg wrappedBinary}
        store_bin=${lib.escapeShellArg storeBinary}
        store_wrapped=${lib.escapeShellArg storeWrappedBinary}
        target="gui/$uid/${agentLabel}"
        plist="/Users/$user/Library/LaunchAgents/${agentLabel}.plist"

        wrapper_inode=$(/usr/bin/stat -f %i "$app_bin" 2>/dev/null || echo "")
        wrapped_inode=$(/usr/bin/stat -f %i "$wrapped_bin" 2>/dev/null || echo "")

        pids=$(/usr/bin/pgrep -u "$uid" -f '/Silex\.app/Contents/MacOS/(\.silex-wrapped|silex)( |$)' || true)
        stale=""
        for pid in $pids; do
          got_path=$(/usr/sbin/lsof -F "fn" -p "$pid" 2>/dev/null \
            | /usr/bin/awk '/^ftxt$/{txt=1; next} txt && /^n/{print substr($0,2); exit} /^f/{txt=0}')
          got_inode=$(/usr/sbin/lsof -F "fi" -p "$pid" 2>/dev/null \
            | /usr/bin/awk '/^ftxt$/{txt=1; next} txt && /^i/{print substr($0,2); exit} /^f/{txt=0}')
          if [ -z "$got_path" ] \
            || [ "$got_path" = "$store_wrapped" ] \
            || [ "$got_path" = "$store_bin" ] \
            || { [ -n "$got_inode" ] && { [ "$got_inode" = "$wrapped_inode" ] || [ "$got_inode" = "$wrapper_inode" ]; }; }
          then
            continue
          fi
          stale="$stale $pid"
        done

        if [ -n "$stale" ]; then
          echo "silex: gracefully stopping stale process(es)$stale before switching to ${cfg.package}"
          # Silex handles SIGTERM via socketpair -> MainWindow::requestQuit() (flushes dirty notes & settings).
          # shellcheck disable=SC2086
          /bin/kill -TERM $stale 2>/dev/null || true
          alive=""
          for _ in $(/usr/bin/seq 1 25); do
            alive=""
            for pid in $stale; do
              /bin/kill -0 "$pid" 2>/dev/null && alive="$alive $pid"
            done
            [ -z "$alive" ] && break
            /bin/sleep 0.2
          done
          if [ -n "$alive" ]; then
            echo "warning: silex: forcing exit on unresponsive stale process(es)$alive" >&2
            # shellcheck disable=SC2086
            /bin/kill -KILL $alive 2>/dev/null || true
            /bin/sleep 0.3
          fi

          if ${if agentEnabled then "true" else "false"}; then
            if /bin/launchctl print "$target" >/dev/null 2>&1; then
              /bin/launchctl kickstart -k "$target" || \
                echo "warning: silex: failed to kickstart $target" >&2
            elif [ -f "$plist" ]; then
              /bin/launchctl bootstrap "gui/$uid" "$plist" || \
                echo "warning: silex: failed to bootstrap $plist" >&2
            fi
          fi
        fi

        # Unregister stale /nix/store/*-silex-*/Applications/Silex.app LaunchServices
        # entries and re-register /Applications/Nix Apps/Silex.app so Spotlight,
        # Dock, and silex:// URLs never drift to an older store generation.
        /bin/launchctl asuser "$uid" /usr/bin/sudo -u "$user" ${lsregisterCleanup} || true
      )
    '');
  };
}
