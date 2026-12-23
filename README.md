# ChessGame

Учебный проект — классические шахматы для двух игроков за одним компьютером. Игра не требует подключения к интернету.

## Технологии

- C# и WPF (XAML) — графический интерфейс.
- C++20 — правила игры и проверка ходов.
- DLL и P/Invoke — связь между C# и C++.
- Visual Studio и GitHub — разработка и командная работа.

## Команда

- Марк Задорожный (FeysheKee) — кодер.
- Руслан Исаханян (rusikww) — тестер.
- Ариана Леонова (salfetos) — ревьюер.

## Требования к сборке

- Windows 10 или 11, x64.
- Visual Studio 2026 (18.x). Рекомендуем актуальную версию 18.11 LTSC или новее для .NET SDK 10.0.4xx.
- В Visual Studio Installer установить рабочие нагрузки «Разработка классических приложений .NET» и «Разработка классических приложений на C++».
- В отдельных компонентах установить .NET 10 SDK, MSVC v145 (C++ x64/x86 Build Tools) и Windows 10/11 SDK.
- Проверить наличие SDK командой `dotnet --list-sdks`, а в Developer PowerShell — `msbuild -version`.

Проект C# использует `net10.0-windows`, проект C++ — `PlatformToolset=v145`. Visual Studio 2022 (17.x) с v143 не является штатной средой сборки решения: она не поддерживает целевую платформу .NET 10 в IDE, а без v145 появляется MSB8020. Не нужно менять TargetFramework или PlatformToolset в файлах проекта.

Документация Microsoft: [совместимость .NET SDK и Visual Studio](https://learn.microsoft.com/dotnet/core/porting/versioning-sdk-msbuild-vs), [MSVC Build Tools](https://learn.microsoft.com/cpp/overview/what-s-new-for-msvc).

## Сборка и запуск

1. Скачать репозиторий: `git clone https://github.com/rusikww/New.git`.
2. Открыть `ChessGame.slnx` в Visual Studio 2026.
3. Выбрать Debug и платформу x64 (не Any CPU и не x86).
4. Собрать решение сочетанием Ctrl + Shift + B. Сначала должна быть собрана библиотека C++, затем WPF.
5. Выбрать Chess.Frontend запускаемым проектом и нажать F5.
6. Повторить сборку с Release | x64 для подготовки релиза.

До объединения игровых веток в main для проверки полной игры переключиться на актуальную игровую ветку, указанную в соответствующем Pull Request.

### Сборка из Developer PowerShell

Выполнять из корня репозитория, открыв Developer PowerShell для VS 2026. Последовательная сборка помогает проверить каждый проект отдельно.

```powershell
msbuild .\Dll1Chess.Backend\Dll1Chess.Backend.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64
dotnet build .\Chess.Frontend\Chess.Frontend.csproj -c Debug -p:Platform=x64
```

Для Release заменить Debug на Release в обеих командах. После успешной сборки DLL должна находиться в `Dll1Chess.Backend\x64\Debug\Chess.Backend.dll` (для Release — в соответствующей папке Release) и автоматически копироваться рядом с Chess.Frontend.exe в выходной каталог WPF.

Если появляется MSB8020, проверить наличие v145 в Visual Studio Installer. Если появляется ошибка Microsoft.DotNet.MSBuildSdkResolver, проверить версию Visual Studio и SDK, затем открыть Developer PowerShell заново. Если DLL не найдена, сначала собрать backend и проверить одинаковые конфигурацию и платформу обоих проектов.

Отдельная диагностическая сборка с v143 и dotnet CLI уже проходила у тестера (Issue #32), но она не подтверждает штатную сборку всего решения. Сборка Debug и Release с v145 и запуск WPF требуют повторной проверки на Windows.

## Структура

- Chess.Frontend — приложение WPF.
- Dll1Chess.Backend — проект библиотеки C++ (Chess.Backend.dll).

## Работа над проектом

Каждое задание выполняется в отдельной ветке. Изменения отправляются через Pull Request и проверяются ревьюером. После объединения с основной веткой соответствующее Issue закрывается.
