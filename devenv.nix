{
  pkgs,
  ...
}:

{
  # Enable built-in C++ support (provides clang, cmake, clang-tools, and ccls)
  languages.cplusplus.enable = true;

  env.APP_NAME = "templater";

  # Add build generators, debuggers, and common C++ libraries
  packages = with pkgs; [
    cmake
    ninja
    clang-tools
    gdb
    pkg-config
  ];

  scripts.build.exec = ''
    cmake --build --preset debug
  '';

  scripts.release.exec = ''
    cmake --preset release
    cmake --build --preset release
  '';

  scripts.install.exec = ''
    release
    cp ./build/release/"$APP_NAME" ~/bin
    cp ./templater.conf ~/.config/templater.conf
  '';

  scripts.uninstall.exec = ''
    rm ~/bin/"$APP_NAME"
    rm ./templater.conf ~/.config/templater.conf
  '';

  scripts.config.exec = ''
    cmake --preset debug
    ln -sf build/debug/compile_commands.json .
  '';

  scripts.clean.exec = ''
    rm -rf build
    rm -rf compile_commands.json
    echo "Cleaned build directory."
  '';

  scripts.run.exec = ''
    build && ./build/debug/$APP_NAME
  '';

  enterShell = ''
    # clear screen in tmux
    printf '\033[H\033[2J'
    echo "C++ devenv ready! Commands: 'build', 'run', 'config', 'clean', 'release'"
  '';
}
