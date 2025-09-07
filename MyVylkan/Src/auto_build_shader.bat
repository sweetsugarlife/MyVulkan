
@echo off  
setlocal  

set GLISLC="E:\vulkan\Bin\glslc.exe"  
set SHADER_DIR=..\Src\shaders
set OUTPUT_DIR=..\Src\shaders

echo Compiling shaders...  

REM 编译所有 .vert 文件  
for %%f in (%SHADER_DIR%\*.vert) do (  
    echo Compiling %%~nxf...  
    %GLISLC% -c "%%f" -o "%OUTPUT_DIR%\%%~nf.vert.spv"  
)  

REM 编译所有 .frag 文件  
for %%f in (%SHADER_DIR%\*.frag) do (  
    echo Compiling %%~nxf...  
    %GLISLC% -c "%%f" -o "%OUTPUT_DIR%\%%~nf.frag.spv"  
)  

echo Finished compiling shaders!  
endlocal  
pause  