@echo off
:: Variables
set MODULES=OsImp
set FW_PATH=C:\ts_mirr\xml\gentool-fw-%gentoolfw_version%\mobilgene_c_generator
set XML_GEN=0

set RANDOM_NUMBER=%RANDOM%

IF NOT DEFINED VALIDATION set VALIDATION_FLAG=
IF [%VALIDATION%]==[false] set VALIDATION_FLAG=
IF [%VALIDATION%]==[true] set VALIDATION_FLAG=-V

:: get path Output Folder
:Loop
	IF [%1]==[-B] set XML_GEN=1
	IF [%1]==[-S] set XML_GEN=2
	IF [%1]==[] GOTO Continue
	IF [%1]==[-O] GOTO GetPath
	IF [%1]==[-o] GOTO GetPath		
	SHIFT
	GOTO Loop
:GetPath
	SHIFT
	SET OUT_FOLDER=%~f1
	ECHO %OUT_FOLDER%
:Continue

:: Check path folder output
IF %OUT_FOLDER%=="" GOTO OUTPUT_PATH_NOT_EXIST

:: get path folder of project
set PRJ_DIR=%OUT_FOLDER%\..\..
:: get abs path
FOR /F %%i IN ("%PRJ_DIR%") DO (set PRJ_DIR=%%~fi)


SET INPUT_FILE_YML=%PRJ_DIR%\Build\input_files.yml
SET BASE_DIR=%PRJ_DIR%
SET MODULE_TOP_PATH=%PRJ_DIR%\Static_Code\Modules

:: The folder names need to be seperated per MCU Family.
:: If you want to add the new MCU, The module path is necessary to add too.
IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_CYTxxx_R44" (
	set OSIMP_MODULE_PATH=OsImp_CYTxxx_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_S32K31x_R44" (
	set OSIMP_MODULE_PATH=OsImp_S32K31x_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_TC3xx_R44" (
	set OSIMP_MODULE_PATH=OsImp_TC3xx_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_TCC71xx_R44" (
	set OSIMP_MODULE_PATH=OsImp_TCC71xx_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_TCN100x_R44" (
	set OSIMP_MODULE_PATH=OsImp_TCN100x_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_U2Ax_R44" (
	set OSIMP_MODULE_PATH=OsImp_U2Ax_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\OsImp_S32Gxxx_R44" (
	set OSIMP_MODULE_PATH=OsImp_S32Gxxx_R44
) ELSE ( 
	:: If the folder name is not included in the MCU list, It is an error.
	GOTO OSIMP_MODULE_PATH_NOT_EXIST
)	

SET BSWMDT=%PRJ_DIR%\Static_Code\Modules\%OSIMP_MODULE_PATH%\generator\Bswmdt_OsImp.template
SET SWCDT=%PRJ_DIR%\Static_Code\Modules\%OSIMP_MODULE_PATH%\generator\Swcdt_Bsw_OsImp.template

:: Run module
IF %XML_GEN%==0 %FW_PATH%\mobilgene_c_generator.exe -B %BASE_DIR% -M %MODULES% -T %MODULE_TOP_PATH% -O %OUT_FOLDER% -I %INPUT_FILE_YML% -L %VALIDATION_FLAG% -G -configuration %FW_PATH%\%MODULES%_%RANDOM_NUMBER%_%XML_GEN%

IF %XML_GEN%==1 %FW_PATH%\mobilgene_c_generator.exe -B %BASE_DIR% -M %MODULES% -T %MODULE_TOP_PATH% -O %OUT_FOLDER% -I %INPUT_FILE_YML% -XML -S %BSWMDT% -L -G -configuration %FW_PATH%\%MODULES%_%RANDOM_NUMBER%_%XML_GEN%

IF %XML_GEN%==2 %FW_PATH%\mobilgene_c_generator.exe -B %BASE_DIR% -M %MODULES% -T %MODULE_TOP_PATH% -O %OUT_FOLDER% -I %INPUT_FILE_YML% -XML -SWCD %SWCDT% -L -G -configuration %FW_PATH%\%MODULES%_%RANDOM_NUMBER%_%XML_GEN%

rem echo "Remove folder template"
IF EXIST %FW_PATH%\%MODULES%_%RANDOM_NUMBER%_%XML_GEN% RMDIR /q /s %FW_PATH%\%MODULES%_%RANDOM_NUMBER%_%XML_GEN%

IF %ERRORLEVEL% == 1 GOTO ERROR

GOTO FINISH

:OUTPUT_PATH_NOT_EXIST
@echo Error : Output Folder path is not exist.
GOTO ERROR

:OSIMP_MODULE_PATH_NOT_EXIST
@echo Error : OsImp module folder is not exist in %PRJ_DIR%\Static_Code\Modules\
GOTO ERROR

:ERROR
rem @echo Generate module %MODULES% : error
EXIT 1

:FINISH
rem @echo Generate %MODULES% finished
EXIT 0

