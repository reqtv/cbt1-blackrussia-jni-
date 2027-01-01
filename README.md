**Проект**

Android JNI-плагин на C++17 для ARM64. Собирается в библиотеку `libplugin.so`.

**Требования**

- Android NDK с `ndk-build`
- Android API 21 или новее

**Сборка**

Откройте терминал в папке проекта.

Windows:

```bat
set ANDROID_NDK_HOME=C:\путь\к\android-ndk
%ANDROID_NDK_HOME%\ndk-build.cmd NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk -j4
```

Linux/macOS:

```sh
export ANDROID_NDK_HOME=/путь/к/android-ndk
"$ANDROID_NDK_HOME/ndk-build" NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk -j4
```

**Результат**

```text
libs\arm64-v8a\libplugin.so
```

**Запуск тестов**

Для локальных тестов нужен g++ с поддержкой C++17.

Windows:

```bat
g++ -std=c++17 -I. tests\text_encoding_test.cpp -o text_encoding_test.exe
text_encoding_test.exe

g++ -std=c++17 -I. tests\textdraw_protocol_test.cpp -o textdraw_protocol_test.exe
textdraw_protocol_test.exe
```

Linux/macOS:

```sh
g++ -std=c++17 -I. tests/text_encoding_test.cpp -o text_encoding_test
./text_encoding_test

g++ -std=c++17 -I. tests/textdraw_protocol_test.cpp -o textdraw_protocol_test
./textdraw_protocol_test
```

**Очистка сборки**

```bat
%ANDROID_NDK_HOME%\ndk-build.cmd clean
```
