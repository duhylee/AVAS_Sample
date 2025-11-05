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
**  SRC-MODULE: Dcm_DspUploadDownload.h                                       **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : C header for Dcm_DspUploadDownload                            **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By             Description                         **
********************************************************************************
** 0.0.1     24-Apr-2020   HueKM          Initial version                     **
** 0.0.2     13-Oct-2020   HueKM          Changes made as per #15766          **
*******************************************************************************/

#ifndef DCM_DSPUPLOADDOWNLOAD_H
#define DCM_DSPUPLOADDOWNLOAD_H

/*******************************************************************************
**                            Macro Definition                                **
*******************************************************************************/
#if ((DCM_TRANSFER_DATA_SERVICE == STD_ON)  || \
     (DCM_TRANSFER_EXIT_SERVICE == STD_ON)  || \
     (DCM_FILE_TRANSFER_SERVICE == STD_ON)  || \
     (DCM_REQUEST_UPLOAD_SERVICE == STD_ON) || \
     (DCM_REQUEST_DOWNLOAD_SERVICE == STD_ON))
#define DCM_UPLOAD_DOWNLOAD_SERVICES_ENABLE
#endif
/*******************************************************************************
**                  Common macro to get operation status                      **
*******************************************************************************/
#ifdef DCM_UPLOAD_DOWNLOAD_SERVICES_ENABLE

#define DCM_UD_CLR_FLAG(i)        (Dcm_UdOpStatus[i] = DCM_UD_INITIAL)
#define DCM_UD_SET_PENDING(i)     (Dcm_UdOpStatus[i] = DCM_UD_PENDING)
#define DCM_UD_SET_FORCE_RCRRP(i) (Dcm_UdOpStatus[i] = DCM_UD_FORCE_RCRRP)

#define DCM_UD_IS_PENDING(i)      (Dcm_UdOpStatus[i] == DCM_UD_PENDING)
#define DCM_UD_IS_FORCE_RCRRP(i)  (Dcm_UdOpStatus[i] == DCM_UD_FORCE_RCRRP)

#define DCM_UD_IS_FLAG_SET(i)     (Dcm_UdOpStatus[i] != DCM_UD_INITIAL)
#define DCM_UD_IS_FLAG_CLEARED(i) (Dcm_UdOpStatus[i] == DCM_UD_INITIAL)

#endif
/*******************************************************************************
**                     Types and Variables definition                         **
*******************************************************************************/
#if (DCM_FILE_TRANSFER_SERVICE == STD_ON)
typedef enum
{
  DCM_UNDEFINED_FILE_OPERATION,
  DCM_ADD_FILE,
  DCM_DELETE_FILE,
  DCM_REPLACE_FILE,
  DCM_READ_FILE,
  DCM_READ_DIR,
  DCM_RESUME_FILE,
} Dcm_FileOperationType;

typedef struct STagDcm_FileInfoType
{
  uint64 blockLength;
  uint64 fileSizeCompressed;
  uint64 fileSizeUnCompressedOrDirInfoLength;

  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pFilePathAndName;

  uint16 filePathAndNameLen;

  Dcm_FileOperationType operationType;

  uint8 dataFormatId;

  uint64 transferFilePosition;
} Dcm_FileInfoType;
#endif

#if (DCM_TRANSFER_DATA_SERVICE == STD_ON)
typedef enum
{
  DCM_UPLOAD_TRANSFER,
  DCM_DOWNLOAD_TRANSFER,
  DCM_READ_FILE_TRANSFER,
  DCM_WRITE_FILE_TRANSFER,
  DCM_NO_TRANSFER,
} Dcm_TransferType;

typedef struct STagDcm_TransferDataType
{
  uint64 fileBlockLength;
  uint64 fileDataLen;
  uint64 remainFileSize;
  uint64 filePosition;

  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pDataRead;
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pDataWrite;
  
  uint32 dataBlockLength;
  uint32 remainMemSize;
  uint32 currentMemAddr;
  uint8 memoryId;

  Dcm_TransferType transferType;

  uint8 blockSeqCounter;
} Dcm_TransferDataType;
#endif

#if ((DCM_TRANSFER_EXIT_SERVICE == STD_ON) && \
     (DCM_TRANSFER_REQUEST_PARAM_RECORD_USED == STD_ON))
typedef struct STagDcm_RequestTransferExitParamRecordType
{
  /* transferRequestParameterRecord in the request message after SID*/
  P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) transferRequestParameterRecord;

  /*output data for transferRequestParameterRecord*/
  P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) transferResponseParameterRecord;

  /* size of transferRequestParameterRecord */
  uint32 transferRequestParameterRecordSize;

  /* size of output data for transferRequestParameterRecord */
  uint32 transferResponseParameterRecordSize;

} Dcm_RequestTransferExitParamRecordType;
#endif
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define DCM_START_SEC_CODE
#include "MemMap.h"

#if (DCM_REQUEST_DOWNLOAD_SERVICE == STD_ON)
extern FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmRequestDownload(
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NrcPtrType pErrorCode);
#endif

#if (DCM_REQUEST_UPLOAD_SERVICE == STD_ON)
extern FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmRequestUpload(
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NrcPtrType pErrorCode);
#endif

#if (DCM_TRANSFER_DATA_SERVICE == STD_ON)
extern FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmTransferData(
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NrcPtrType pErrorCode);
#endif

#if (DCM_TRANSFER_EXIT_SERVICE == STD_ON)
FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmRequestTransferExit(
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NrcPtrType pErrorCode);
#endif

#if (DCM_FILE_TRANSFER_SERVICE == STD_ON)
extern FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmRequestFileTransfer(
  Dcm_OpStatusType OpStatus,
  Dcm_MsgContextPtrType pMsgContext,
  Dcm_NrcPtrType pErrorCode);
#endif

extern FUNC(void, DCM_CODE) Dcm_InitUploadDownloadServices(void);

extern FUNC(void, DCM_CODE) Dcm_ClearTransferDataProcess(void);

extern FUNC(void, DCM_CODE) Dcm_UploadDownloadServicesPending(
  boolean resPendConfirm,
  Dcm_MsgContextPtrType pMsgContext);

extern FUNC(void, DCM_CODE) Dcm_CancelUploadDownloadServices(void);

#define DCM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
**                                 End of File                                **
*******************************************************************************/
