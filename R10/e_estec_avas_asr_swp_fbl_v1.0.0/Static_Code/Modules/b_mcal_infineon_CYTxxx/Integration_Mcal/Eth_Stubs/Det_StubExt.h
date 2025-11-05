/**EB_Automotive_C_Source_File */

#if (!defined DET_STUBEXT_H)
#define DET_STUBEXT_H

/*  MISRA-C:2004 Deviation List
 *
 *  MISRA-1) Deviated Rule: 19.13 (advisory)
 *    The # and ## preprocessor operators shoud not be used
 *
 *    Reason: On windows console systems the defensive programming
 *    macros are used to print e.g. failed conditions.
 */
#include <TSAutosar.h>                        /* EB specific standard types */

#ifdef TS_POLYSPACE
#include <assert.h>
#endif /* TS_POLYSPACE */

/* Extension of the plain DET stub with EB specific defensive programming
 * stuff */

/* defaults if nothing is configured in Det_StubCfg.h */

#ifndef DET_DEFENSIVE_PROGRAMMING_ENABLED
#define DET_DEFENSIVE_PROGRAMMING_ENABLED STD_ON
#endif
#ifndef DET_PRECONDITION_ASSERT_ENABLED
#define DET_PRECONDITION_ASSERT_ENABLED  STD_ON
#endif
#ifndef DET_POSTCONDITION_ASSERT_ENABLED
#define DET_POSTCONDITION_ASSERT_ENABLED STD_ON
#endif
#ifndef DET_UNREACHABLE_CODE_ASSERT_ENABLED
#define DET_UNREACHABLE_CODE_ASSERT_ENABLED STD_ON
#endif
#ifndef DET_INVARIANT_ASSERT_ENABLED
#define DET_INVARIANT_ASSERT_ENABLED     STD_ON
#endif
#ifndef DET_STATIC_ASSERT_ENABLED
#define DET_STATIC_ASSERT_ENABLED        STD_ON
#endif

/*------------------[dynamic assertions]------------------------------------*/

/*------------------[preconditions]-----------------------------------------*/

#if (defined DET_PRECONDITION_ASSERT)
#error DET_PRECONDITION_ASSERT is already defined
#endif

#if (defined DET_PRECONDITION_ASSERT_NO_EVAL)
#error DET_PRECONDITION_ASSERT_NO_EVAL is already defined
#endif

#if (DET_PRECONDITION_ASSERT_ENABLED == STD_ON)

#if (defined DET_E_PRECONDITION_ASSERT_FAILED)
#error DET_E_PRECONDITION_ASSERT_FAILED is already defined
#endif
/** \brief Reserved error value for precondition assertions */
#define DET_E_PRECONDITION_ASSERT_FAILED 230U

#if (defined DET_PRECONDITION_ASSERT_PRINT)
#error DET_PRECONDITION_ASSERT_PRINT is already defined
#endif

#if (TS_ARCH_FAMILY == TS_WINDOWS)
/* Deviation MISRA-1 <+3> */
#define DET_PRECONDITION_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId) \
  Det_PreconditionAssertPrint(                                          \
    (ModuleId), (InstanceId), (ApiId), __FILE__, __LINE__, #Condition)
#else /* TS_ARCH_FAMILY != TS_WINDOWS */
/** \brief Internal helper macro */
#define DET_PRECONDITION_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId)
#endif

/** \brief Report a precondition assertion
 **
 ** Use this macro in BSW modules to check a defensive programming
 ** precondition assertion.
 **
 ** \param[in] Condition The condition check
 ** \param[in] ModuleId The id of the reporting module
 ** \param[in] InstanceId The instance Id of the reporting module
 ** \param[in] ApiId The Api function where the check failed */
#ifdef TS_POLYSPACE
  #define DET_PRECONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId) \
  assert(Condition)
#else /* TS_POLYSPACE */
#define DET_PRECONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId) \
  do                                                                    \
  {                                                                     \
    if (!(Condition))                                                   \
    {                                                                   \
      DET_PRECONDITION_ASSERT_NO_EVAL(                                  \
        (Condition), (ModuleId), (InstanceId), (ApiId));                \
    }                                                                   \
  }                                                                     \
  while (0)
#endif /* TS_POLYSPACE */

/** \brief Report a precondition assertion
 **
 ** Use this macro in BSW modules to check a defensive programming
 ** precondition assertion.
 **
 ** \param[in] Condition The condition check, which will not be evaluated
 ** \param[in] ModuleId The id of the reporting module
 ** \param[in] InstanceId The instance Id of the reporting module
 ** \param[in] ApiId The Api function where the check failed */
#define DET_PRECONDITION_ASSERT_NO_EVAL(Condition, ModuleId, InstanceId, ApiId) \
  do                                                                            \
  {                                                                             \
    DET_PRECONDITION_ASSERT_PRINT(                                              \
      (Condition), (ModuleId), (InstanceId), (ApiId));                          \
    (void)Det_ReportError(                                                      \
      (ModuleId), (InstanceId), (ApiId),                                        \
      DET_E_PRECONDITION_ASSERT_FAILED);                                        \
  }                                                                             \
  while (0)

#else /* DET_PRECONDITION_ASSERT_ENABLED == STD_OFF */
#define DET_PRECONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId)
#define DET_PRECONDITION_ASSERT_NO_EVAL(Condition, ModuleId, InstanceId, ApiId)
#endif

/*------------------[postconditions]----------------------------------------*/
#if (defined DET_POSTCONDITION_ASSERT)
#error DET_POSTCONDITION_ASSERT is already defined
#endif

#if (DET_POSTCONDITION_ASSERT_ENABLED == STD_ON)

#if (defined DET_E_POSTCONDITION_ASSERT_FAILED)
#error DET_E_POSTCONDITION_ASSERT_FAILED is already defined
#endif
/** \brief Reserved error value for postcondition assertions */
#define DET_E_POSTCONDITION_ASSERT_FAILED 231U

#if (defined DET_POSTCONDITION_ASSERT_PRINT)
#error DET_POSTCONDITION_ASSERT_PRINT is already defined
#endif

#if (TS_ARCH_FAMILY == TS_WINDOWS)
/* Deviation MISRA-1 <+3> */
#define DET_POSTCONDITION_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId) \
  Det_PostconditionAssertPrint(                                         \
    (ModuleId), (InstanceId), (ApiId), __FILE__, __LINE__, #Condition)
#else /* TS_ARCH_FAMILY != TS_WINDOWS */
/** \brief Internal helper macro */
#define DET_POSTCONDITION_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId)
#endif

/** \brief Report a postcondition assertion
 **
 ** Use this macro in BSW modules to check a defensive programming
 ** postcondition assertion.
 **
 ** \param[in] Condition The condition check
 ** \param[in] ModuleId The id of the reporting module
 ** \param[in] InstanceId The instance Id of the reporting module
 ** \param[in] ApiId The Api function where the check failed */
#ifdef TS_POLYSPACE
  #define DET_POSTCONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId) \
  assert(Condition)
#else /* TS_POLYSPACE */
#define DET_POSTCONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId) \
  do                                                                    \
  {                                                                     \
    if (!(Condition))                                                   \
    {                                                                   \
      DET_POSTCONDITION_ASSERT_PRINT(                                   \
        (Condition), (ModuleId), (InstanceId), (ApiId));                \
      (void)Det_ReportError(                                            \
        (ModuleId), (InstanceId), (ApiId),                              \
        DET_E_POSTCONDITION_ASSERT_FAILED);                             \
    }                                                                   \
  }                                                                     \
  while (0)
#endif /* TS_POLYSPACE */

#else /* DET_POSTCONDITION_ASSERT_ENABLED == STD_OFF */
#define DET_POSTCONDITION_ASSERT(Condition, ModuleId, InstanceId, ApiId)
#endif

/*------------------[unreachable code assertions]---------------------------*/
#if (defined DET_UNREACHABLE_CODE_ASSERT)
#error DET_UNREACHABLE_CODE_ASSERT is already defined
#endif

#if (DET_UNREACHABLE_CODE_ASSERT_ENABLED == STD_ON)

#if (defined DET_E_UNREACHABLE_CODE_ASSERT_FAILED)
#error DET_E_UNREACHABLE_CODE_ASSERT_FAILED is already defined
#endif
/** \brief Reserved error value for unreachable code assertions */
#define DET_E_UNREACHABLE_CODE_ASSERT_FAILED 232U

#if (defined DET_UNREACHABLE_CODE_ASSERT_PRINT)
#error DET_UNREACHABLE_CODE_ASSERT_PRINT is already defined
#endif

#if (TS_ARCH_FAMILY == TS_WINDOWS)
#define DET_UNREACHABLE_CODE_ASSERT_PRINT(ModuleId, InstanceId, ApiId)  \
  Det_UnreachableCodeAssertPrint(                                       \
    (ModuleId), (InstanceId), (ApiId), __FILE__, __LINE__)
#else /* TS_ARCH_FAMILY != TS_WINDOWS */
/** \brief Internal helper macro */
#define DET_UNREACHABLE_CODE_ASSERT_PRINT(ModuleId, InstanceId, ApiId)
#endif

#define DET_INTERNAL_API_ID 0xFFU


/** \brief Report a unreachable code assertion
 **
 ** Use this macro in BSW modules to mark unreachable code as part of
 ** defensive programming.
 **
 ** \param[in] ModuleId The id of the reporting module
 ** \param[in] InstanceId The instance Id of the reporting module
 ** \param[in] ApiId The Api function where the check failed */
#define DET_UNREACHABLE_CODE_ASSERT(ModuleId, InstanceId, ApiId)        \
  do                                                                    \
  {                                                                     \
    DET_UNREACHABLE_CODE_ASSERT_PRINT(                                  \
      (ModuleId), (InstanceId), (ApiId));                               \
    (void)Det_ReportError(                                              \
      (ModuleId), (InstanceId), (ApiId),                                \
      DET_E_UNREACHABLE_CODE_ASSERT_FAILED);                            \
  }                                                                     \
  while (0)

#else /* DET_UNREACHABLE_CODE_ASSERT_ENABLED == STD_OFF */
#define DET_UNREACHABLE_CODE_ASSERT(ModuleId, InstanceId, ApiId)
#endif

/*------------------[invariant assertions]----------------------------------*/
#if (defined DET_INVARIANT_ASSERT)
#error DET_INVARIANT_ASSERT is already defined
#endif

#if (DET_INVARIANT_ASSERT_ENABLED == STD_ON)

#if (defined DET_E_INVARIANT_ASSERT_FAILED)
#error DET_E_INVARIANT_ASSERT_FAILED is already defined
#endif
/** \brief Reserved error value for invariant assertions */
#define DET_E_INVARIANT_ASSERT_FAILED 233U

#if (TS_ARCH_FAMILY == TS_WINDOWS)
/* Deviation MISRA-1 <+3> */
#define DET_INVARIANT_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId) \
  Det_InvariantAssertPrint(                                             \
    (ModuleId), (InstanceId), (ApiId), __FILE__, __LINE__, #Condition)
#else /* TS_ARCH_FAMILY != TS_WINDOWS */
/** \brief Internal helper macro */
#define DET_INVARIANT_ASSERT_PRINT(Condition, ModuleId, InstanceId, ApiId)
#endif

/** \brief Report a invariant assertion
 **
 ** Use this macro in BSW modules to check a defensive programming invariant
 ** assertion.
 **
 ** \param[in] Condition The condition check
 ** \param[in] ModuleId The id of the reporting module
 ** \param[in] InstanceId The instance Id of the reporting module
 ** \param[in] ApiId The Api function where the check failed */
#ifdef TS_POLYSPACE
  #define DET_INVARIANT_ASSERT(Condition, ModuleId, InstanceId, ApiId)    \
  assert(Condition)
  
#else /* TS_POLYSPACE */
#define DET_INVARIANT_ASSERT(Condition, ModuleId, InstanceId, ApiId)    \
  do                                                                    \
  {                                                                     \
    if (!(Condition))                                                   \
    {                                                                   \
      DET_INVARIANT_ASSERT_PRINT(                                       \
        (Condition), (ModuleId), (InstanceId), (ApiId));                \
      (void)Det_ReportError(                                            \
        (ModuleId), (InstanceId), (ApiId),                              \
        DET_E_INVARIANT_ASSERT_FAILED);                                 \
    }                                                                   \
  }                                                                     \
  while (0)
#endif /* TS_POLYSPACE */

#else /* DET_INVARIANT_ASSERT_ENABLED == STD_OFF */
#define DET_INVARIANT_ASSERT(Condition, ModuleId, InstanceId, ApiId)
#endif

/*------------------[static assertions]-------------------------------------*/
#if (defined DET_STATIC_ASSERT)
#error DET_STATIC_ASSERT is already defined
#endif

#if (DET_STATIC_ASSERT_ENABLED == STD_ON)

#if (defined DET_STATIC_ASSERT_JOIN)
#error DET_STATIC_ASSERT_JOIN is already defined
#endif
#if (defined DET_STATIC_ASSERT_JOIN_HLP)
#error DET_STATIC_ASSERT_JOIN_HLP is already defined
#endif
/** \brief Internal helper macro */
#define DET_STATIC_ASSERT_JOIN(X,Y) DET_STATIC_ASSERT_JOIN_HLP(X,Y)
/** \brief Internal helper macro */
/* Deviation MISRA-1 */
#define DET_STATIC_ASSERT_JOIN_HLP(X,Y) X##Y

/** \brief Report a static assertion
 **
 ** Use this macro in BSW modules to check a static compile time assertion as
 ** part of defensive programming.  With this macro you can check
 ** - size of types and size of global variables
 ** - alignment of global variables
 ** - padding in structures
 **
 ** The macro cannot be used for non-static check involving quantities which
 ** cannot be computed by the compiler at compile time.
 **
 ** This macro must only be used from global file scope, especially at places
 ** where global declarations can be done.  Do not use it inside of a function
 ** scope.  Do not use a trailing semicolon after DET_STATIC_ASSERT().  In the
 ** case of a disabled DET_STATIC_ASSERT() macro a trailing semicolon would
 ** lead to a single semicolon outside of a function body which is not allowed
 ** in C syntax.
 **
 ** Examples:
 **
 ** Ensure the correct size of a data type:
 ** - typedef uint8 Mod_IdHandleType;
 ** - DET_STATIC_ASSERT(sizeof(Mod_IdHandleType) == 1U)
 **
 ** Ensure correct alignment of the data type (32-bit in this case):
 ** - Mod_IdHandleType Mod_GlobalIdHandle;
 ** - DET_STATIC_ASSERT((&Mod_GlobalIdHandle & 3U) == 0U)
 **
 ** Technical background: If the \a expr is evaluated to be false the macro
 ** defines an array type with negative array size.  This is an invalid
 ** construct in ANSI C and leads to a compiler error.  The type name is
 ** typically included in the compiler's error message.  It includes the
 ** string "StaticAssertFailed" and also the line number on which the macro
 ** DET_STATIC_ASSERT() is placed.  From that the user can infer which static
 ** assert failed.
 **
 ** \param[in] expr The assertion expression */
#define DET_STATIC_ASSERT(expr)                                         \
  typedef uint8 DET_STATIC_ASSERT_JOIN(DetStaticAssertFailedInLine,__LINE__)[ \
    (expr) ? 1 : -1];
#else /* DET_STATIC_ASSERT_ENABLED == STD_OFF */
#define DET_STATIC_ASSERT(expr)
#endif

/*------------------[defensive programming]---------------------------------*/

#define EBSTUBS_START_SEC_CODE
#include <EBStubs_MemMap.h>

#if (TS_ARCH_FAMILY == TS_WINDOWS)

#if (DET_PRECONDITION_ASSERT_ENABLED == STD_ON)
/** \brief Print failed precondition assertion
 **
 ** Internal helper function to print a failed precondition. */
extern FUNC(void, EBSTUBS_CODE) Det_PreconditionAssertPrint(
   uint16 ModuleId, uint8 InstanceId, uint8 ApiId,
   const char *File, uint32 Line, const char *Condition);
#endif /* if (DET_PRECONDITION_ASSERT_ENABLED == STD_ON) */

#if (DET_POSTCONDITION_ASSERT_ENABLED == STD_ON)
/** \brief Print failed postcondition assertion
 **
 ** Internal helper function to print a failed Postcondition. */
extern FUNC(void, EBSTUBS_CODE) Det_PostconditionAssertPrint(
   uint16 ModuleId, uint8 InstanceId, uint8 ApiId,
   const char *File, uint32 Line, const char *Condition);
#endif /* if (DET_POSTCONDITION_ASSERT_ENABLED == STD_ON) */

#if (DET_UNREACHABLE_CODE_ASSERT_ENABLED == STD_ON)
/** \brief Print unreachable code assertion
 **
 ** Internal helper function to print if execution reaches unreachable
 ** code. */
extern FUNC(void, EBSTUBS_CODE) Det_UnreachableCodeAssertPrint(
   uint16 ModuleId, uint8 InstanceId, uint8 ApiId,
   const char *File, uint32 Line);
#endif /* if (DET_UNREACHABLE_CODE_ASSERT_ENABLED == STD_ON) */

#if (DET_INVARIANT_ASSERT_ENABLED == STD_ON)
/** \brief Print failed invariant assertion
 **
 ** Internal helper function to print a failed invariant assertion. */
extern FUNC(void, EBSTUBS_CODE) Det_InvariantAssertPrint(
   uint16 ModuleId, uint8 InstanceId, uint8 ApiId,
   const char *File, uint32 Line, const char *Condition);
#endif /* if (DET_INVARIANT_ASSERT_ENABLED == STD_ON) */

#endif  /* TS_ARCH_FAMILY == TS_WINDOWS */

#define EBSTUBS_STOP_SEC_CODE
#include <EBStubs_MemMap.h>

#endif /* !defined DET_STUBEXT_H */
