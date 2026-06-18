{
  description = "Wrapper utility around awww/swaybg for Niri wallpapers";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachSystem [ "x86_64-linux" "aarch64-linux" ] (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};

        rei-args = pkgs.fetchFromCodeberg {
          owner = "vyn";
          repo = "rei-args";
          rev = "6e8b2e7d497bb248be9f577b4eba0f1255b9a95e";
          sha256 = "1fzg2w61hydlbxnxwjdwnfac8z41764jf3f6b0mdg81lph760bfi";
        };

      in
      {
        packages.default = pkgs.stdenv.mkDerivation {
          pname = "niri-wallpaper";
          version = "1.0";

          src = ./.;

          nativeBuildInputs = [ pkgs.cmake ];

          preConfigure = ''
            mkdir -p external/rei-args
            cp -r ${rei-args}/. external/rei-args/
            chmod -R +w external/rei-args
          '';

          installPhase = ''
            mkdir -p $out/bin
            cp niri-wallpaper $out/bin/
          '';

          meta = {
            description = "Wrapper utility around awww and/or swaybg to display wallpapers on Niri";
            homepage = "https://codeberg.org/vyn/niri-wallpaper";
            platforms = pkgs.lib.platforms.linux;
            mainProgram = "niri-wallpaper";
          };
        };

        devShells.default = pkgs.mkShell {
          nativeBuildInputs = [ pkgs.cmake ];
        };
      }
    );
}
