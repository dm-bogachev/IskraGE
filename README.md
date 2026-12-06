IskraGE

Win64:
scripts\build-win64.bat
scripts\build-win64.bat -Config Release
WSL:
scripts\build-wsl.bat
scripts\build-wsl.bat -Config Release -Distro Ubuntu-22.04

Run:
scripts\run-win64.bat
scripts\run-win64.bat -Config Release
scripts\run-wsl.bat
scripts\run-wsl.bat -Distro Ubuntu-22.04
./scripts/run-linux64.sh

## Лицензия
Проект находится в разработке. Лицензия будет выбрана до первого релиза.
До этого момента все права защищены (см. LICENSE). Внешние вклады (pull requests) пока не принимаются.