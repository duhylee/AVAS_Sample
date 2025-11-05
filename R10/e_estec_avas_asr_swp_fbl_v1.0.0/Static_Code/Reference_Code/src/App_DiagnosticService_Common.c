/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/

/*******************************************************************************
**                                                                            **
** (C) 2021 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
**                                                                            **
**  FILE-NAME : App_DiagnosticService_Common_R44.c                            **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains the API definitions for SW-C Sample of Dcm **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: yes                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By              Description                        **
********************************************************************************
** 0.0.1     14-Nov-2020   HueKM           Initial Version                    **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "App_DiagnosticService_R44.h"

#if (defined(DCM_FOTA_USED) || defined(DCM_FOTA_USED_FBL))
#include "Fota_Diag.h"
#endif

#if((DCM_DEM_CONFIGURED == STD_OFF) && (DCM_NVM_CONFIGURED == STD_OFF))
#include "Mcu.h"
#endif 

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
uint8 AppDcm_GaaProgrammingData[4] = {0x00, 0x00, 0x00, 0x00};
#endif

uint8 AppDcm_GucSID = 0U;
uint8 AppDcm_GucReqType = 0U;
uint16 AppDcm_GusDataSize = 0U;
uint16 AppDcm_GusSourceAddress = 0U;
Dcm_ConfirmationStatusType AppDcm_GddConfirmationStatus = 0U;

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
/*******************************************************************************
** Function Name        : AppDcm_StartProtocol                                **
**                                                                            **
** Description          : This function allows the application to examine     **
**                        the environment conditions and enable/disable       **
**                        further processing of the protocol.                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - ProtocolType : Type of the protocol to be started.                       **
** - TesterSourceAddress : source address of the tester.                      **
** - ConnectionId : Unique connection identifier.                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful.                                     **
**   - RTE_E_CallbackDCMRequestServices_E_NOT_OK : Request was not successful.**
**   - RTE_E_CallbackDCMRequestServices_E_PROTOCOL_NOT_ALLOWED :              **
**     Protocol not allowed.                                                  **
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_CallbackDCMRequestServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_StartProtocol(
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress, 
	VAR(uint16, AUTOMATIC) ConnectionId)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_StopProtocol                                 **
**                                                                            **
** Description          : This function informs the application of            **
**                        the protocol stop.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - ProtocolType : Type of the protocol to be stopped.                       **
** - TesterSourceAddress : source address of the tester.                      **
** - ConnectionId : Unique connection identifier.                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful.                                     **
**   - RTE_E_CallbackDCMRequestServices_E_NOT_OK : Request was not successful.**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_CallbackDCMRequestServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_StopProtocol(
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress, 
	VAR(uint16, AUTOMATIC) ConnectionId)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_DiagnosticSessionControlNotification         **
**                                                                            **
** Description          : This function notifies session transition.          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
*******************************************************************************/
#if defined(RTE_RUNNABLE_DiagnosticSessionControlNotification)
FUNC(void, SWC_DiagnosticService_CODE) AppDcm_DiagnosticSessionControlNotification(void)
{
	Rte_ModeType_DcmDiagnosticSessionControl LddPrevMode;
	Rte_ModeType_DcmDiagnosticSessionControl LddNextMode;

	Rte_Mode_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface(
	&LddPrevMode, &LddNextMode);

	#if((DCM_DEM_CONFIGURED == STD_OFF) && (DCM_NVM_CONFIGURED == STD_OFF))
	if((LddPrevMode != DCM_DEFAULT_SESSION) && (LddNextMode == DCM_DEFAULT_SESSION))
	{
		Mcu_PerformReset();
	}
	#endif
}
#endif 

/*******************************************************************************
** Function Name        : AppDcm_UploadDownloadServices_                      **
**                        ProcessTransferDataRead                             **
**                                                                            **
** Description          : This function is used to request memory data        **
**                        identified by the parameter memoryAddress and       **
**                        memorySize from the UDS request message.            **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus: Status of the current operation                                **
** - MemoryIdentifier: Identifier of the Memory Block, if the parameter       **
**   is not used it shall be set to 0.                                        **
** - MemoryAddress: Starting address of server memory to which data is to be  **
**   retrieved.                                                               **
** - MemorySize: Number of bytes in the MemoryData                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - MemoryData: Data read (Points to the diagnostic buffer in DCM)           **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Dcm_ReturnReadMemoryType:                                                **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_UploadDownloadServices_E_NOT_OK : Request was not successful     **
**   - RTE_E_UploadDownloadServices_DCM_E_PENDING: Request is not yet finished**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessTransferDataRead(
	VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, 
	VAR(uint8, AUTOMATIC) MemoryIdentifier, 
	VAR(uint32, AUTOMATIC) MemoryAddress, 
	VAR(uint32, AUTOMATIC) MemorySize, 
	P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) MemoryData, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
	Std_ReturnType LddRetVal = RTE_E_OK;
	
	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_UploadDownloadServices_ProcessRequestDownload**
**                                                                            **
** Description          : This function will start a download process         **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus: Status of the current operation                                **
** - DataFormatIdentifier:                                                    **
**   Bit 7 - 4: Compression Method                                            **
**   Bit 3 - 0: Encrypting method                                             **
** - MemoryIdentifier: Identifier of the Memory Block, if the parameter       **
**   is not used it shall be set to 0.                                        **
** - MemoryAddress: Starting address of server memory to which data is to be  **
**   written.                                                                 **
** - MemorySize: Uncompressed memory size in bytes                            **
**                                                                            **
** InOut parameter      :                                                     **
** - BlockLength: Max Number of bytes for one Dcm_WriteMemory                 **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_UploadDownloadServices_E_NOT_OK : Request was not successful     **
**   - RTE_E_UploadDownloadServices_DCM_E_PENDING: Request is not yet finished**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestDownload(
	VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, 
	VAR(uint8, AUTOMATIC) DataFormatIdentifier, 
	VAR(uint8, AUTOMATIC) MemoryIdentifier, 
	VAR(uint32, AUTOMATIC) MemoryAddress, 
	VAR(uint32, AUTOMATIC) MemorySize, 
	P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
	Std_ReturnType LddRetVal = RTE_E_OK;


	#if (defined(DCM_FOTA_USED) || defined(DCM_FOTA_USED_FBL))
	/* Add for FOTA */
	LddRetVal = Fota_RequestDownload(OpStatus,DataFormatIdentifier,MemoryAddress,MemorySize,BlockLength,ErrorCode);
	#endif 

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_UploadDownloadServices_                      **
**                        ProcessTransferDataWrite                            **
**                                                                            **
** Description          : The function is used to write memory data identified**
**                        by the parameter memoryAddress and memorySize.      **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus : Status of the current operation                               **
** - MemoryIdentifier : Identifier of the Memory Block, if the parameter      **
**   is not used it shall be set to 0.                                        **
** - MemoryAddress : Starting address of server memory to which data          **
**   is copy to. If it�셲 not used (e.g. if the data is compressed)            **
**   this parameter shall be set to 0.                                        **
** - MemorySize : Number of bytes in the MemoryData                           **
** - MemoryData : Data to write (Points to the diagnostic buffer in DCM)      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Dcm_ReturnWriteMemoryType:                                               **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_UploadDownloadServices_E_NOT_OK : Request was not successful     **
**   - RTE_E_UploadDownloadServices_DCM_E_PENDING: Request is not yet finished**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessTransferDataWrite(
	VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, 
	VAR(uint8, AUTOMATIC) MemoryIdentifier, 
	VAR(uint32, AUTOMATIC) MemoryAddress, 
	VAR(uint32, AUTOMATIC) MemorySize, 
	P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) MemoryData, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
	Std_ReturnType LddRetVal = RTE_E_OK;
	
	#if (defined(DCM_FOTA_USED) || defined(DCM_FOTA_USED_FBL))
	/* Add for FOTA */
	LddRetVal = Fota_DataTransfer(OpStatus,MemoryIdentifier,MemoryAddress,MemorySize,MemoryData);
	if(LddRetVal == DCM_WRITE_FAILED)
	{
		*ErrorCode = DCM_E_GENERALPROGRAMMINGFAILURE;
	}
	#endif
	
	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_UploadDownloadServices_                      **
**                        ProcessRequestTransferExit                          **
**                                                                            **
** Description          : This function is used to                            **
**                        terminate a download or uploadprocess.              **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus: Status of the current operation                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType:                                                          **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_UploadDownloadServices_E_NOT_OK : Request was not successful     **
**   - RTE_E_UploadDownloadServices_DCM_E_PENDING: Request is not yet finished**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestTransferExit(
	VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
	P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) LpMemoryData = NULL_PTR;
	P2VAR(uint32, AUTOMATIC, DCM_APPL_DATA) LulParameterRecordSize = NULL_PTR;
	Std_ReturnType LddRetVal = RTE_E_OK;

	#if (defined(DCM_FOTA_USED) || defined(DCM_FOTA_USED_FBL))
	/* Add for FOTA */
	LddRetVal = Fota_RequestTransferExit(OpStatus,LpMemoryData,LulParameterRecordSize,ErrorCode);
	#endif 

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : AppDcm_UploadDownloadServices_ProcessRequestUpload  **
**                                                                            **
** Description          : This function will start a upload process           **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus: Status of the current operation                                **
** - DataFormatIdentifier:                                                    **
**   Bit 7 - 4: Compression Method                                            **
**   Bit 3 - 0: Encrypting method                                             **
** - MemoryIdentifier: Identifier of the Memory Block, if the parameter       **
**   is not used it shall be set to 0.                                        **
** - MemoryAddress: Starting address of server memory to which data is to be  **
**   written.                                                                 **
** - MemorySize: Uncompressed memory size in bytes                            **
**                                                                            **
** InOut parameter      :                                                     **
** - BlockLength: Max Number of bytes for one Dcm_WriteMemory                 **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_UploadDownloadServices_E_NOT_OK : Request was not successful     **
**   - RTE_E_UploadDownloadServices_DCM_E_PENDING: Request is not yet finished**
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_UploadDownloadServices_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestUpload(
	VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, 
	VAR(uint8, AUTOMATIC) DataFormatIdentifier, 
	VAR(uint8, AUTOMATIC) MemoryIdentifier, 
	VAR(uint32, AUTOMATIC) MemoryAddress, 
	VAR(uint32, AUTOMATIC) MemorySize, 
	P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : ServiceRequestManufacturerNotification_Confirmation **
**                                                                            **
** Description          : This function notifies the confirmation of          **
**                        diagnostic service.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - SID : Value of service identifier                                        **
** - ReqType : Addressing type of the request                                 **
**   (0 = physical request, 1 = functional request)                           **
** - ConnectionId : Unique connection identifier                              **
** - ConfirmationStatus : Confirmation of a successful transmission or a      **
**   transmission error of a diagnostic service.                              **
** - ProtocolType : Type of Dcm Protocol                                      **
** - TesterSourceAddress : source address of the tester                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_ServiceRequestNotification_E_NOT_OK : Request was not successful **
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_ServiceRequestNotification_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestManufacturerNotification_Confirmation(
	VAR(uint8, AUTOMATIC) SID, 
	VAR(uint8, AUTOMATIC) ReqType, 
	VAR(uint16, AUTOMATIC) ConnectionId, 
	VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, 
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	AppDcm_GucSID = SID;
	AppDcm_GucReqType = ReqType;
	AppDcm_GusSourceAddress = TesterSourceAddress;
	AppDcm_GddConfirmationStatus = ConfirmationStatus;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : ServiceRequestManufacturerNotification_Indication   **
**                                                                            **
** Description          : This function notifies the confirmation of          **
**                        diagnostic service.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - SID : Value of service identifier                                        **
** - RequestData : Complete request data (diagnostic buffer),                 **
**   except the service ID                                                    **
** - DataSize : Number of valid bytes in the RequestData parameter            **
** - ReqType : Addressing type of the request                                 **
**   (0 = physical request, 1 = functional request)                           **
** - ConnectionId : Unique connection identifier                              **
** - ProtocolType : Type of the protocol to be indicated                      **
** - TesterSourceAddress : source address of the tester                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_ServiceRequestNotification_E_NOT_OK : Request was not successful **
**   - RTE_E_ServiceRequestNotification_E_REQUEST_NOT_ACCEPTED :              **
**     Request not accepted                                                   **
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_ServiceRequestNotification_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestManufacturerNotification_Indication(
	VAR(uint8, AUTOMATIC) SID, 
	P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, 
	VAR(uint16, AUTOMATIC) DataSize, 
	VAR(uint8, AUTOMATIC) ReqType, 
	VAR(uint16, AUTOMATIC) ConnectionId, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, 
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	*ErrorCode = DCM_POS_RESP;

	AppDcm_GucSID = SID;
	AppDcm_GusDataSize = DataSize;
	AppDcm_GucReqType = ReqType;
	AppDcm_GusSourceAddress = TesterSourceAddress;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : ServiceRequestSupplierNotification_Confirmation     **
**                                                                            **
** Description          : This function notifies the confirmation of          **
**                        diagnostic service.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - SID : Value of service identifier                                        **
** - ReqType : Addressing type of the request                                 **
**   (0 = physical request, 1 = functional request)                           **
** - ConnectionId : Unique connection identifier                              **
** - ConfirmationStatus : Confirmation of a successful transmission or a      **
**   transmission error of a diagnostic service.                              **
** - ProtocolType : Type of Dcm Protocol                                      **
** - TesterSourceAddress : source address of the tester                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_ServiceRequestNotification_E_NOT_OK : Request was not successful **
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_ServiceRequestNotification_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE)ServiceRequestSupplierNotification_Confirmation(
	VAR(uint8, AUTOMATIC) SID, 
	VAR(uint8, AUTOMATIC) ReqType, 
	VAR(uint16, AUTOMATIC) ConnectionId, 
	VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, 
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	AppDcm_GucSID = SID;
	AppDcm_GucReqType = ReqType;
	AppDcm_GusSourceAddress = TesterSourceAddress;
	AppDcm_GddConfirmationStatus = ConfirmationStatus;

	return LddRetVal;
}
#endif

/*******************************************************************************
** Function Name        : ServiceRequestSupplierNotification_Indication       **
**                                                                            **
** Description          : This function notifies the indication of            **
**                        diagnostic service.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - SID : Value of service identifier                                        **
** - RequestData : Complete request data (diagnostic buffer),                 **
**   except the service ID                                                    **
** - DataSize : Number of valid bytes in the RequestData parameter            **
** - ReqType : Addressing type of the request                                 **
**   (0 = physical request, 1 = functional request)                           **
** - ConnectionId : Unique connection identifier                              **
** - ProtocolType : Type of the protocol to be indicated                      **
** - TesterSourceAddress : source address of the tester                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_ServiceRequestNotification_E_NOT_OK : Request was not successful **
**   - RTE_E_ServiceRequestNotification_E_REQUEST_NOT_ACCEPTED :              **
**     Request not accepted                                                   **
**                                                                            **
*******************************************************************************/
#if defined(RTE_E_ServiceRequestNotification_E_NOT_OK)
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestSupplierNotification_Indication(
	VAR(uint8, AUTOMATIC) SID, 
	P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, 
	VAR(uint16, AUTOMATIC) DataSize, 
	VAR(uint8, AUTOMATIC) ReqType, 
	VAR(uint16, AUTOMATIC) ConnectionId, 
	P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, 
	VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, 
	VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
	Std_ReturnType LddRetVal = RTE_E_OK;

	*ErrorCode = DCM_POS_RESP;

	AppDcm_GucSID = SID;
	AppDcm_GusDataSize = DataSize;
	AppDcm_GucReqType = ReqType;
	AppDcm_GusSourceAddress = TesterSourceAddress;

	return LddRetVal;
}
#endif

#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
