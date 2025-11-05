@echo off
:: Variables
set MODULES=OsCommon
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


:: Stub for ioc_arxml
rem COPY "%PRJ_DIR%\Static_Code\Reference_Code\stub\os_ioc.arxml_" "%PRJ_DIR%\Generated\Bsw_Output\xml\os_ioc.arxml"

SET INPUT_FILE_YML=%PRJ_DIR%\Build\input_files.yml
SET BASE_DIR=%PRJ_DIR%
SET MODULE_TOP_PATH=%PRJ_DIR%\Static_Code\Modules
::Since the folder names of the OS module are separated differently, it is necessary to add code 
::(additional code is required when adding new MCU).
IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_CYTXXX_R44" (
	set OS_MODULE_PATH=Os_CYTXXX_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_ORINX_FSI_R44" (
	set OS_MODULE_PATH=Os_ORINX_FSI_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_S32Gxxx_R44" (
	set OS_MODULE_PATH=Os_S32Gxxx_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_S32K31x_R44" (
	set OS_MODULE_PATH=Os_S32K31x_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_R44" (       :: The OS folder name of the TC3XX MCU is using an unusual name.
	set OS_MODULE_PATH=Os_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_TC3xx_R44" ( ::Code added in advance to prepare for when the OS folder name of the TC3XX MCU changes.
	set OS_MODULE_PATH=Os_TC3xx_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_TCN100x_R44" (
	set OS_MODULE_PATH=Os_TCN100x_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_U2Ax_R44" (
	set OS_MODULE_PATH=Os_U2Ax_R44
) ELSE IF EXIST "%PRJ_DIR%\Static_Code\Modules\Os_TCC71xx_R44" (
	set OS_MODULE_PATH=Os_TCC71xx_R44
) ELSE ( 
	::If it's not on the MCU List, it's an error.
	GOTO OS_MODULE_PATH_NOT_EXIST
)

SET BSWMDT=%PRJ_DIR%\Static_Code\Modules\%OS_MODULE_PATH%\generator\Bswmdt_Os.template
SET SWCDT=%PRJ_DIR%\Static_Code\Modules\%OS_MODULE_PATH%\generator\Swcdt_Bsw_Os.template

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

:OS_MODULE_PATH_NOT_EXIST
@echo Error : Os module folder is not exist. %PRJ_DIR%\Static_Code\Modules\
GOTO ERROR

:ERROR
rem @echo Generate module %MODULES% : error
EXIT 1

:FINISH
rem @echo Generate %MODULES% finished
EXIT 0

