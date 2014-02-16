
@ECHO OFF

IF NOT EXIST ..\Build mkdir ..\Build

pushd ..\Build
IF EXIST "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\bin\cl.exe" (
    cmake -G"Visual Studio 12 Win64" ../CMake
) ELSE (
    IF EXIST "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\bin\cl.exe" (
        cmake -G"Visual Studio 11 Win64" ../CMake
    ) ELSE (
        IF EXIST "C:\Program Files\Microsoft Visual Studio 12.0\VC\bin\cl.exe" (
            cmake -G"Visual Studio 12" ../CMake
        ) ELSE (
            IF EXIST "C:\Program Files\Microsoft Visual Studio 11.0\VC\bin\cl.exe" (
                cmake -G"Visual Studio 11" ../CMake
            ) ELSE (
                @echo on
                echo No supported Visual Studio install found.
            )
        )
    )
)


popd

