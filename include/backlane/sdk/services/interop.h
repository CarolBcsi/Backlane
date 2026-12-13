/* AUTO-GENERATED from ABCFramework/sdk/templates/services/interop.h.in - DO NOT EDIT DIRECTLY */
#pragma once

#include "backlane/sdk/base.h"

#define BACKLANE_SIGNATURE_SERVICE_V1_ID "backlane.interop.signature"
#define BACKLANE_SIGNATURE_SERVICE_V1_VERSION 1u
#define BACKLANE_SIGNATURE_SERVICE_V2_ID BACKLANE_SIGNATURE_SERVICE_V1_ID
#define BACKLANE_SIGNATURE_SERVICE_V2_VERSION 2u
#define BACKLANE_SIGNATURE_SERVICE_V3_ID BACKLANE_SIGNATURE_SERVICE_V1_ID
#define BACKLANE_SIGNATURE_SERVICE_V3_VERSION 3u
#define BACKLANE_SIGNATURE_BATCH_MAX_PATTERNS_V3 128u
#define BACKLANE_SIGNATURE_LAYOUT_MAX_FIELDS_V2 32u
#define BACKLANE_SIGNATURE_LAYOUT_MAX_WITNESSES_V2 32u
#define BACKLANE_HOOK_SERVICE_V1_ID "backlane.interop.hook"
#define BACKLANE_HOOK_SERVICE_V1_VERSION 1u
#define BACKLANE_PATCH_SERVICE_V1_ID "backlane.interop.patch"
#define BACKLANE_PATCH_SERVICE_V1_VERSION 1u

#ifdef __cplusplus
extern "C" {
#endif

typedef enum BacklaneHookKindV1 {
    BACKLANE_HOOK_V1_FUNCTION = 1,
    BACKLANE_HOOK_V1_IAT = 2,
    BACKLANE_HOOK_V1_EXPORT = 3,
    BACKLANE_HOOK_V1_VTABLE = 4
} BacklaneHookKindV1;

typedef struct BacklaneHookRequestV1 {
    uint32_t struct_size;
    uint32_t kind;
    uintptr_t target;
    void* detour;
    BacklaneStringViewV1 label;
} BacklaneHookRequestV1;

typedef struct BacklaneSignatureServiceV1 {
    uint32_t struct_size;
    uint32_t service_version;
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *resolve)(
        void* user,
        BacklaneStringViewV1 module_name,
        BacklaneStringViewV1 section_name,
        BacklaneStringViewV1 pattern,
        uintptr_t* address);
} BacklaneSignatureServiceV1;

typedef enum BacklaneSignatureMemberAccessV2 {
    BACKLANE_SIGNATURE_MEMBER_READ_V2 = 1,
    BACKLANE_SIGNATURE_MEMBER_WRITE_V2 = 2,
    BACKLANE_SIGNATURE_MEMBER_ADDRESS_V2 = 4
} BacklaneSignatureMemberAccessV2;

/* Seeds identify fields in the original instructions; they are never fallback values. */
typedef struct BacklaneSignatureFieldV2 {
    uint32_t struct_size;
    BacklaneStringViewV1 id;
    uint32_t seed_offset;
    uint32_t alignment;
} BacklaneSignatureFieldV2;

typedef struct BacklaneSignatureMemberV2 {
    uint32_t struct_size;
    uint32_t field_index;
    int32_t addend; /* instruction member offset = field offset + addend */
    uint32_t width; /* bytes read/written; address-only uses do not access the field */
    uint32_t access; /* BacklaneSignatureMemberAccessV2 flags */
} BacklaneSignatureMemberV2;

/* Witnesses begin at function entry with the object in RCX (Windows x64). */
typedef struct BacklaneSignatureWitnessV2 {
    uint32_t struct_size;
    BacklaneStringViewV1 id;
    BacklaneStringViewV1 pattern;
    const BacklaneSignatureMemberV2* members;
    uint32_t member_count;
} BacklaneSignatureWitnessV2;

typedef struct BacklaneSignatureLayoutRequestV2 {
    uint32_t struct_size;
    BacklaneStringViewV1 module_name;
    BacklaneStringViewV1 section_name;
    const BacklaneSignatureFieldV2* fields;
    uint32_t field_count;
    const BacklaneSignatureWitnessV2* witnesses;
    uint32_t witness_count;
} BacklaneSignatureLayoutRequestV2;

typedef struct BacklaneSignatureServiceV2 {
    uint32_t struct_size;
    uint32_t service_version;
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *resolve)(
        void* user, BacklaneStringViewV1 module_name, BacklaneStringViewV1 section_name,
        BacklaneStringViewV1 pattern, uintptr_t* address);
    /* Lifecycle/Worker only. Caller owns the arrays, in declaration order.
       Counts must equal request counts. For a live plugin context, once the request prefix and output
       counts/pointers are valid, failure clears both arrays. Success publishes
       a complete, validated layout: one offset for every declared field and one address per declared
       witness, where a witness the module no longer contains is published as zero and contributes no
       field evidence. An ambiguous witness fails the call with BACKLANE_STATUS_V1_CONFLICT.
       No handle or host object escapes. */
    BacklaneStatusV1 (BACKLANE_CALL *resolve_layout)(
        void* user, const BacklaneSignatureLayoutRequestV2* request,
        uintptr_t* addresses, uint32_t address_count,
        uint32_t* offsets, uint32_t offset_count);
} BacklaneSignatureServiceV2;

typedef struct BacklaneSignatureServiceV3 {
    uint32_t struct_size;
    uint32_t service_version;
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *resolve)(
        void* user, BacklaneStringViewV1 module_name, BacklaneStringViewV1 section_name,
        BacklaneStringViewV1 pattern, uintptr_t* address);
    BacklaneStatusV1 (BACKLANE_CALL *resolve_layout)(
        void* user, const BacklaneSignatureLayoutRequestV2* request,
        uintptr_t* addresses, uint32_t address_count,
        uint32_t* offsets, uint32_t offset_count);
    /* Lifecycle/Worker only. Each result is independently OK, NOT_FOUND, or
       CONFLICT; addresses are zero unless the corresponding result is OK. */
    BacklaneStatusV1 (BACKLANE_CALL *resolve_batch)(
        void* user, BacklaneStringViewV1 module_name, BacklaneStringViewV1 section_name,
        const BacklaneStringViewV1* patterns, uint32_t count,
        uint32_t* status_codes, uintptr_t* addresses);
} BacklaneSignatureServiceV3;

typedef struct BacklaneHookServiceV1 {
    uint32_t struct_size;
    uint32_t service_version;
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *create)(
        void* user,
        const BacklaneHookRequestV1* request,
        uintptr_t* original,
        BacklaneGenerationHandleV1* handle);
    BacklaneStatusV1 (BACKLANE_CALL *release)(
        void* user, BacklaneGenerationHandleV1 handle);
    BacklaneStatusV1 (BACKLANE_CALL *begin_callback)(
        void* user,
        BacklaneGenerationHandleV1 hook,
        BacklaneGenerationHandleV1* callback_lease);
    BacklaneStatusV1 (BACKLANE_CALL *end_callback)(
        void* user, BacklaneGenerationHandleV1 callback_lease);
} BacklaneHookServiceV1;

typedef struct BacklanePatchServiceV1 {
    uint32_t struct_size;
    uint32_t service_version;
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *apply)(
        void* user,
        uintptr_t address,
        BacklaneByteSpanV1 replacement,
        BacklaneStringViewV1 label,
        BacklaneGenerationHandleV1* handle);
    BacklaneStatusV1 (BACKLANE_CALL *release)(
        void* user, BacklaneGenerationHandleV1 handle);
} BacklanePatchServiceV1;

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif
#define BACKLANE_HOOK_SERVICE_V2_ID      BACKLANE_HOOK_SERVICE_V1_ID
#define BACKLANE_HOOK_SERVICE_V2_VERSION 2u

typedef enum BacklaneHookKindV2 {
    BACKLANE_HOOK_V2_FUNCTION      = 1, /* Inline code hook at target (FollowJmp unless NO_FOLLOW_JMP) */
    BACKLANE_HOOK_V2_IAT           = 2, /* PE IAT slot hook: target_module + import_module + symbol_name/ordinal */
    BACKLANE_HOOK_V2_EXPORT        = 3, /* DLL export: module_name + symbol_name -> GetProcAddress -> FollowJmp */
    BACKLANE_HOOK_V2_VTABLE_SLOT   = 4, /* Direct 8-byte function pointer variable / vtable entry slot at target */
    BACKLANE_HOOK_V2_OBJECT_VTABLE = 5, /* Per-object shadow VTable: target=object*, vtable_index, vtable_method_count */
    BACKLANE_HOOK_V2_SIGNATURE     = 6  /* Resolve pattern in module_name/section_name -> FollowJmp (Lifecycle/Worker only, requires interop-signature) */
} BacklaneHookKindV2;

typedef enum BacklaneHookFlagsV2 {
    BACKLANE_HOOK_FLAG_V2_NONE          = 0u,
    BACKLANE_HOOK_FLAG_V2_START_ENABLED = 1u << 0, /* Default is DISABLED (Dalamud-style, eliminates startup race) */
    BACKLANE_HOOK_FLAG_V2_NO_FOLLOW_JMP = 1u << 1  /* Do not resolve JMP/thunk chains for FUNCTION/EXPORT/SIGNATURE */
} BacklaneHookFlagsV2;

/* Higher priority runs OUTERMOST (intercepts call earlier, observes return value later).
 * Equal priority breaks ties in FIFO registration order. */
typedef enum BacklaneHookPriorityV2 {
    BACKLANE_HOOK_PRIORITY_V2_LOWEST  = -1000,
    BACKLANE_HOOK_PRIORITY_V2_LOW     = -100,
    BACKLANE_HOOK_PRIORITY_V2_NORMAL  = 0,
    BACKLANE_HOOK_PRIORITY_V2_HIGH    = 100,
    BACKLANE_HOOK_PRIORITY_V2_HIGHEST = 1000
} BacklaneHookPriorityV2;

typedef struct BacklaneHookSpecV2 {
    uint32_t struct_size;
    uint32_t kind;                 /* BacklaneHookKindV2 */
    uint32_t flags;                /* BacklaneHookFlagsV2 bitmask */
    int32_t  priority;             /* Clamped to [-1000, 1000] for plugins; host reserves outside range */
    uintptr_t target;              /* FUNCTION: code addr; VTABLE_SLOT: void** slot addr; OBJECT_VTABLE: object* */
    void* detour;                  /* Required plugin detour function pointer */
    BacklaneStringViewV1 label;     /* Required safe token identifying this hook */
    BacklaneStringViewV1 module_name;   /* EXPORT/SIGNATURE: target DLL; IAT: host module (empty = main exe) */
    BacklaneStringViewV1 secondary_name;/* IAT: imported DLL name; SIGNATURE: PE section name (e.g. ".text") */
    BacklaneStringViewV1 symbol_or_pattern; /* EXPORT/IAT: symbol name; SIGNATURE: IDA byte pattern */
    uint32_t ordinal_or_index;     /* IAT: hint/ordinal (0 if by name); OBJECT_VTABLE: vtable method index */
    uint32_t vtable_method_count;  /* OBJECT_VTABLE: total virtual methods in vtable (required > ordinal_or_index) */
} BacklaneHookSpecV2;

typedef struct BacklaneHookInfoV2 {
    uint32_t struct_size;
    uint32_t kind;                 /* Resolved BacklaneHookKindV2 */
    uint32_t flags;                /* Output flags (e.g. bit 0 = currently enabled) */
    uint32_t chain_index;          /* 0-based position in target chain at creation time */
    uintptr_t resolved_target;     /* Canonical target address after FollowJmp / symbol / IAT / signature resolution */
    uintptr_t original;            /* Immutable host next_stub callable pointer: invokes next hook in chain or raw original */
    BacklaneGenerationHandleV1 handle;
} BacklaneHookInfoV2;

typedef struct BacklaneHookStateV2 {
    uint32_t struct_size;
    uint32_t enabled;              /* 0 = disabled, 1 = enabled */
    uint32_t chain_index;          /* Current 0-based position among active hooks (UINT32_MAX if disabled) */
    uint32_t chain_length;         /* Total logical hooks currently attached to this target */
    int32_t  priority;
    uint32_t reserved;
    uint64_t in_flight;            /* Approximate live in-flight callback count */
    uintptr_t resolved_target;
} BacklaneHookStateV2;

typedef struct BacklaneHookServiceV2 {
    /* V1 binary-compatible prefix */
    uint32_t struct_size;
    uint32_t service_version;      /* BACKLANE_HOOK_SERVICE_V2_VERSION (2u) */
    void* user;
    BacklaneStatusV1 (BACKLANE_CALL *create)(
        void* user,
        const BacklaneHookRequestV1* request,
        uintptr_t* original,
        BacklaneGenerationHandleV1* handle);
    BacklaneStatusV1 (BACKLANE_CALL *release)(
        void* user, BacklaneGenerationHandleV1 handle);
    BacklaneStatusV1 (BACKLANE_CALL *begin_callback)(
        void* user,
        BacklaneGenerationHandleV1 hook,
        BacklaneGenerationHandleV1* callback_lease);
    BacklaneStatusV1 (BACKLANE_CALL *end_callback)(
        void* user, BacklaneGenerationHandleV1 callback_lease);

    /* V2 additions */
    BacklaneStatusV1 (BACKLANE_CALL *create_v2)(
        void* user,
        const BacklaneHookSpecV2* spec,
        BacklaneHookInfoV2* info);
    BacklaneStatusV1 (BACKLANE_CALL *enable)(
        void* user, BacklaneGenerationHandleV1 handle);
    BacklaneStatusV1 (BACKLANE_CALL *disable)(
        void* user, BacklaneGenerationHandleV1 handle);
    BacklaneStatusV1 (BACKLANE_CALL *state)(
        void* user, BacklaneGenerationHandleV1 handle, BacklaneHookStateV2* out_state);
    /* Read memory with pristine pre-hook bytes overlaid by the host. */
    BacklaneStatusV1 (BACKLANE_CALL *read_original_bytes)(
        void* user, uintptr_t address, BacklaneMutableByteSpanV1 destination);
} BacklaneHookServiceV2;

#ifdef __cplusplus
}
#endif
