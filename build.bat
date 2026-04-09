@echo off
cd /d "C:\!_Cluster\Project1"
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" Project1.vcxproj /p:Configuration=Release /p:Platform=x64 /v:minimal
pause
