@echo off
rem 直境 LevelSim のビルド（x64 Native Tools Command Prompt for VS で実行）
cd /d %~dp0
cl /nologo /EHsc /O2 /std:c++17 /utf-8 /I. /I..\..\直境 sim.cpp ..\..\直境\Trap.cpp ..\..\直境\Config.cpp /Fe:LevelSim.exe
