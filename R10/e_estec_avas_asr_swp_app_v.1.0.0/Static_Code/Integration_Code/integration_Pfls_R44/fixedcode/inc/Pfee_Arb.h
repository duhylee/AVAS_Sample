/*******************************************************************************
**                                                                            **
**  (C) 2024 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Pfee_Arb.h                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Function Arbitraion on control logic depending on flash type  **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/
/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 1.0.0    24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/

#ifndef PFEE_LOGIC_ARBITRATION_H
#define PFEE_LOGIC_ARBITRATION_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"

#if (PFEE_PFLASH_SUPPORT == STD_ON)
  #include "Pfee_LogicIf.h"
#else   
  #include "Dfee_LogicIf.h"
#endif  

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if (PFEE_PFLASH_SUPPORT == STD_ON)
  #define Fee_Logic_Init                  PFLogic_Init
  #define Fee_Logic_WriteDataBlockHead    PFLogic_WriteDataBlockHead
  #define Fee_Logic_WriteDataBlockBody    PFLogic_WriteDataBlockBody
  #define Fee_Logic_WriteDataBlockTrailer PFLogic_WriteDataBlockTrailer
  #define Fee_Logic_ReadBlockReq          PFLogic_ReadBlockReq
  #define Fee_Logic_GetBlockStatus        PFLogic_GetBlockStatus
  #define Fee_Logic_ReadBlockDone         PFLogic_ReadBlockDone
  #define Fee_Logic_WriteBlockDone        PFLogic_WriteBlockDone
  #define Fee_Logic_IsBlockWritable       PFLogic_IsBlockWritable
  #define Fee_Logic_Get_FlsJobResult      PFLogic_GetJobResult

  #if (PFEE_CANCEL_SUPPORT == STD_ON)   
    #define Fee_Logic_Cancel                PFLogic_Cancel
  #endif

  #define Fee_Logic_PartitionErase                PFLogic_PartitionErase
  #define Fee_Logic_SwapNextPartitionMngWrite     PFLogic_SwapNextPartitionMngWrite
  #define Fee_Logic_SwapNextPartitionDone         PFLogic_SwapNextPartitionDone
  #define Fee_Logic_GetCurrentPatition            PFLogic_GetCurrentPatition
  #define Fee_Logic_GetNextPatition               PFLogic_GetNextPatition
  #define Fee_Logic_GetMngStatus                  PFLogic_GetMngStatus
#else
  #define Fee_Logic_Init                          DFLogic_Init                       
  #define Fee_Logic_WriteDataBlockHead            DFLogic_WriteDataBlockHead         
  #define Fee_Logic_WriteDataBlockBody            DFLogic_WriteDataBlock             
  #define Fee_Logic_WriteDataBlockTrailer         DFLogic_WriteDataBlockTrailer      
  #define Fee_Logic_ReadBlockReq                  DFLogic_ReadBlockReq               
  #define Fee_Logic_GetBlockStatus                DFLogic_GetBlockStatus             
  #define Fee_Logic_ReadBlockDone                 DFLogic_ReadBlockDone              
  #define Fee_Logic_WriteBlockDone                DFLogic_WriteBlockDone             
  #define Fee_Logic_IsBlockWritable               DFLogic_IsBlockWritable            
  #define Fee_Logic_Get_FlsJobResult              DFLogic_Get_FlsJobResult    

  #if (PFEE_CANCEL_SUPPORT == STD_ON)         
    #define Fee_Logic_Cancel                        DFLogic_Cancel                    
  #endif
  
  #define Fee_Logic_PartitionErase                DFLogic_PartitionErase             
  #define Fee_Logic_SwapNextPartitionMngWrite     DFLogic_SwapNextPartitionMngWrite  
  #define Fee_Logic_SwapNextPartitionDone         DFLogic_SwapNextPartitionDone      
  #define Fee_Logic_GetCurrentPatition            DFLogic_GetCurrentPatition         
  #define Fee_Logic_GetNextPatition               DFLogic_GetNextPatition            
#endif


#endif /* PFEE_LOGIC_ARBITRATION_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
