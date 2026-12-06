## Решения

- 32-битные сборки (Windows/Linux) не поддерживаются: целевые платформы — Windows x64 и Linux x64
  (см. PROJECT.md, раздел 3). CMake прерывает конфигурацию на не-64-битных целях.
- Папки сборки: build/win64, build/linux64, build/wsl.
- WSL-сборка выполняется во внутренней ФС WSL (~/.cache/iskrage/wsl), результаты копируются обратно.

## Состояние проекта (для нового диалога)
- Выполнено: репозиторий, CMake (FetchContent + кэш в download/, исходники SDL в external/),
  SDL 3.4.22 (zlib), окно, обработка Escape/клавиш, скрипты сборки.
- Скрипты: scripts/build-win64.ps1, build-linux64.sh, build-wsl.ps1/.sh. Только 64 бита.
- Папки сборки: build/win64, build/linux64, build/wsl.
- Лицензия: пока all rights reserved (LICENSE), выбор отложен до релиза, кандидат — MIT.
- Язык комментариев в коде: английский.
- Следующая тема: класс Application, RAII, обработка ошибок, логирование, структура цикла.