;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; POSITION                 0   xyz         0     NONE   float   xyz 
; NORMAL                   0   xyz         1     NONE   float   xyz 
; UV                       0   xy          2     NONE   float   xy  
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float   xyzw
; TEXCOORD                 0   xyz         1     NONE   float   xyz 
; TEXCOORD                 1   xyz         2     NONE   float   xyz 
; TEXCOORD                 2   xy          3     NONE   float   xy  
;
; shader debug name: 5a5f521f978baad8079dd12829243fd0.pdb
; shader hash: 5a5f521f978baad8079dd12829243fd0
;
; Pipeline Runtime Information: 
;
;PSVRuntimeInfo:
; Vertex Shader
; OutputPositionPresent=1
; MinimumExpectedWaveLaneCount: 0
; MaximumExpectedWaveLaneCount: 4294967295
; UsesViewID: false
; SigInputElements: 3
; SigOutputElements: 4
; SigPatchConstOrPrimElements: 0
; SigInputVectors: 3
; SigOutputVectors[0]: 4
; SigOutputVectors[1]: 0
; SigOutputVectors[2]: 0
; SigOutputVectors[3]: 0
; EntryFunctionName: VS
;
;
; Input signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; POSITION                 0                              
; NORMAL                   0                              
; UV                       0                              
;
; Output signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; SV_Position              0          noperspective       
; TEXCOORD                 0                 linear       
; TEXCOORD                 1                 linear       
; TEXCOORD                 2                 linear       
;
; Buffer Definitions:
;
; cbuffer gObjectConstants
; {
;
;   struct hostlayout.gObjectConstants
;   {
;
;       struct hostlayout.struct.ObjectConstants
;       {
;
;           row_major float4x4 world;                 ; Offset:    0
;       
;       } gObjectConstants;                           ; Offset:    0
;
;   
;   } gObjectConstants;                               ; Offset:    0 Size:    64
;
; }
;
; cbuffer gFrameConstants
; {
;
;   struct hostlayout.gFrameConstants
;   {
;
;       struct hostlayout.struct.FrameConstants
;       {
;
;           row_major float4x4 view;                  ; Offset:    0
;           row_major float4x4 invView;               ; Offset:   64
;           row_major float4x4 proj;                  ; Offset:  128
;           row_major float4x4 invProj;               ; Offset:  192
;           row_major float4x4 viewProj;              ; Offset:  256
;           row_major float4x4 invViewProj;           ; Offset:  320
;           float4 viewPos;                           ; Offset:  384
;           float2 renderTargetSize;                  ; Offset:  400
;           float2 invRenderTargetSize;               ; Offset:  408
;           float nearZ;                              ; Offset:  416
;           float farZ;                               ; Offset:  420
;           float totalTime;                          ; Offset:  424
;           float deltaTime;                          ; Offset:  428
;           float4 ambientLight;                      ; Offset:  432
;           struct struct.Light
;           {
;
;               int type;                             ; Offset:  448
;               float3 pad;                           ; Offset:  452
;               float3 strength;                      ; Offset:  464
;               float falloffStart;                   ; Offset:  476
;               float3 direction;                     ; Offset:  480
;               float falloffEnd;                     ; Offset:  492
;               float3 position;                      ; Offset:  496
;               float spotlightPower;                 ; Offset:  508
;           
;           } lights[16];;                            ; Offset:  448
;
;           int numLights;                            ; Offset: 1472
;       
;       } gFrameConstants;                            ; Offset:    0
;
;   
;   } gFrameConstants;                                ; Offset:    0 Size:  1476
;
; }
;
;
; Resource Bindings:
;
; Name                                 Type  Format         Dim      ID      HLSL Bind  Count
; ------------------------------ ---------- ------- ----------- ------- -------------- ------
; gObjectConstants                  cbuffer      NA          NA     CB0            cb0     1
; gFrameConstants                   cbuffer      NA          NA     CB1            cb2     1
;
;
; ViewId state:
;
; Number of inputs: 10, outputs: 14
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 0, 1, 2 }
;   output 1 depends on inputs: { 0, 1, 2 }
;   output 2 depends on inputs: { 0, 1, 2 }
;   output 3 depends on inputs: { 0, 1, 2 }
;   output 4 depends on inputs: { 0, 1, 2 }
;   output 5 depends on inputs: { 0, 1, 2 }
;   output 6 depends on inputs: { 0, 1, 2 }
;   output 8 depends on inputs: { 4, 5, 6 }
;   output 9 depends on inputs: { 4, 5, 6 }
;   output 10 depends on inputs: { 4, 5, 6 }
;   output 12 depends on inputs: { 8 }
;   output 13 depends on inputs: { 9 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

%dx.types.Handle = type { i8* }
%dx.types.CBufRet.f32 = type { float, float, float, float }
%hostlayout.gObjectConstants = type { %hostlayout.struct.ObjectConstants }
%hostlayout.struct.ObjectConstants = type { [4 x <4 x float>] }
%hostlayout.gFrameConstants = type { %hostlayout.struct.FrameConstants }
%hostlayout.struct.FrameConstants = type { [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], <4 x float>, <2 x float>, <2 x float>, float, float, float, float, <4 x float>, [16 x %struct.Light], i32 }
%struct.Light = type { i32, <3 x float>, <3 x float>, float, <3 x float>, float, <3 x float>, float }

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

define void @VS() {
  %gFrameConstants_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 1, i32 2, i1 false), !dbg !204 ; line:151 col:23  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %gObjectConstants_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 0, i32 0, i1 false), !dbg !204 ; line:151 col:23  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 0, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !205, metadata !206), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 320, 32) func:"VS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 1, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !205, metadata !208), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 352, 32) func:"VS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !209, metadata !210), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !209, metadata !211), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  %5 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !209, metadata !212), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  %6 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 0, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !209, metadata !213), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  %7 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 1, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %7, i64 0, metadata !209, metadata !214), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  %8 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 2, i32 undef), !dbg !204 ; line:151 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !209, metadata !215), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 192, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !209, metadata !216), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 224, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !209, metadata !210), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !209, metadata !211), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !209, metadata !212), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !209, metadata !213), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %7, i64 0, metadata !209, metadata !214), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %8, i64 0, metadata !209, metadata !217), !dbg !204 ; var:"vin" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  %9 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 0), !dbg !218 ; line:154 col:67  ; CBufferLoadLegacy(handle,regIndex)
  %10 = extractvalue %dx.types.CBufRet.f32 %9, 0, !dbg !218 ; line:154 col:67
  %11 = extractvalue %dx.types.CBufRet.f32 %9, 1, !dbg !218 ; line:154 col:67
  %12 = extractvalue %dx.types.CBufRet.f32 %9, 2, !dbg !218 ; line:154 col:67
  %13 = extractvalue %dx.types.CBufRet.f32 %9, 3, !dbg !218 ; line:154 col:67
  %14 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 1), !dbg !218 ; line:154 col:67  ; CBufferLoadLegacy(handle,regIndex)
  %15 = extractvalue %dx.types.CBufRet.f32 %14, 0, !dbg !218 ; line:154 col:67
  %16 = extractvalue %dx.types.CBufRet.f32 %14, 1, !dbg !218 ; line:154 col:67
  %17 = extractvalue %dx.types.CBufRet.f32 %14, 2, !dbg !218 ; line:154 col:67
  %18 = extractvalue %dx.types.CBufRet.f32 %14, 3, !dbg !218 ; line:154 col:67
  %19 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 2), !dbg !218 ; line:154 col:67  ; CBufferLoadLegacy(handle,regIndex)
  %20 = extractvalue %dx.types.CBufRet.f32 %19, 0, !dbg !218 ; line:154 col:67
  %21 = extractvalue %dx.types.CBufRet.f32 %19, 1, !dbg !218 ; line:154 col:67
  %22 = extractvalue %dx.types.CBufRet.f32 %19, 2, !dbg !218 ; line:154 col:67
  %23 = extractvalue %dx.types.CBufRet.f32 %19, 3, !dbg !218 ; line:154 col:67
  %24 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 3), !dbg !218 ; line:154 col:67  ; CBufferLoadLegacy(handle,regIndex)
  %25 = extractvalue %dx.types.CBufRet.f32 %24, 0, !dbg !218 ; line:154 col:67
  %26 = extractvalue %dx.types.CBufRet.f32 %24, 1, !dbg !218 ; line:154 col:67
  %27 = extractvalue %dx.types.CBufRet.f32 %24, 2, !dbg !218 ; line:154 col:67
  %28 = extractvalue %dx.types.CBufRet.f32 %24, 3, !dbg !218 ; line:154 col:67
  %29 = fmul fast float %6, %10, !dbg !219 ; line:154 col:23
  %FMad29 = call float @dx.op.tertiary.f32(i32 46, float %7, float %15, float %29), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad28 = call float @dx.op.tertiary.f32(i32 46, float %8, float %20, float %FMad29), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad27 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %25, float %FMad28), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %30 = fmul fast float %6, %11, !dbg !219 ; line:154 col:23
  %FMad26 = call float @dx.op.tertiary.f32(i32 46, float %7, float %16, float %30), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad25 = call float @dx.op.tertiary.f32(i32 46, float %8, float %21, float %FMad26), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad24 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %26, float %FMad25), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %31 = fmul fast float %6, %12, !dbg !219 ; line:154 col:23
  %FMad23 = call float @dx.op.tertiary.f32(i32 46, float %7, float %17, float %31), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad22 = call float @dx.op.tertiary.f32(i32 46, float %8, float %22, float %FMad23), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad21 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %27, float %FMad22), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %32 = fmul fast float %6, %13, !dbg !219 ; line:154 col:23
  %FMad20 = call float @dx.op.tertiary.f32(i32 46, float %7, float %18, float %32), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad19 = call float @dx.op.tertiary.f32(i32 46, float %8, float %23, float %FMad20), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %FMad18 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %28, float %FMad19), !dbg !219 ; line:154 col:23  ; FMad(a,b,c)
  %33 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !220 ; line:154 col:12
  call void @llvm.dbg.value(metadata float %FMad27, i64 0, metadata !221, metadata !213), !dbg !220 ; var:"posWorld" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad24, i64 0, metadata !221, metadata !214), !dbg !220 ; var:"posWorld" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad21, i64 0, metadata !221, metadata !217), !dbg !220 ; var:"posWorld" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad18, i64 0, metadata !221, metadata !210), !dbg !220 ; var:"posWorld" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  %34 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 16), !dbg !222 ; line:155 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %35 = extractvalue %dx.types.CBufRet.f32 %34, 0, !dbg !222 ; line:155 col:47
  %36 = extractvalue %dx.types.CBufRet.f32 %34, 1, !dbg !222 ; line:155 col:47
  %37 = extractvalue %dx.types.CBufRet.f32 %34, 2, !dbg !222 ; line:155 col:47
  %38 = extractvalue %dx.types.CBufRet.f32 %34, 3, !dbg !222 ; line:155 col:47
  %39 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 17), !dbg !222 ; line:155 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %40 = extractvalue %dx.types.CBufRet.f32 %39, 0, !dbg !222 ; line:155 col:47
  %41 = extractvalue %dx.types.CBufRet.f32 %39, 1, !dbg !222 ; line:155 col:47
  %42 = extractvalue %dx.types.CBufRet.f32 %39, 2, !dbg !222 ; line:155 col:47
  %43 = extractvalue %dx.types.CBufRet.f32 %39, 3, !dbg !222 ; line:155 col:47
  %44 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 18), !dbg !222 ; line:155 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %45 = extractvalue %dx.types.CBufRet.f32 %44, 0, !dbg !222 ; line:155 col:47
  %46 = extractvalue %dx.types.CBufRet.f32 %44, 1, !dbg !222 ; line:155 col:47
  %47 = extractvalue %dx.types.CBufRet.f32 %44, 2, !dbg !222 ; line:155 col:47
  %48 = extractvalue %dx.types.CBufRet.f32 %44, 3, !dbg !222 ; line:155 col:47
  %49 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 19), !dbg !222 ; line:155 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %50 = extractvalue %dx.types.CBufRet.f32 %49, 0, !dbg !222 ; line:155 col:47
  %51 = extractvalue %dx.types.CBufRet.f32 %49, 1, !dbg !222 ; line:155 col:47
  %52 = extractvalue %dx.types.CBufRet.f32 %49, 2, !dbg !222 ; line:155 col:47
  %53 = extractvalue %dx.types.CBufRet.f32 %49, 3, !dbg !222 ; line:155 col:47
  %54 = fmul fast float %FMad27, %35, !dbg !223 ; line:155 col:17
  %FMad17 = call float @dx.op.tertiary.f32(i32 46, float %FMad24, float %40, float %54), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad16 = call float @dx.op.tertiary.f32(i32 46, float %FMad21, float %45, float %FMad17), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad15 = call float @dx.op.tertiary.f32(i32 46, float %FMad18, float %50, float %FMad16), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %55 = fmul fast float %FMad27, %36, !dbg !223 ; line:155 col:17
  %FMad14 = call float @dx.op.tertiary.f32(i32 46, float %FMad24, float %41, float %55), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad13 = call float @dx.op.tertiary.f32(i32 46, float %FMad21, float %46, float %FMad14), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad12 = call float @dx.op.tertiary.f32(i32 46, float %FMad18, float %51, float %FMad13), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %56 = fmul fast float %FMad27, %37, !dbg !223 ; line:155 col:17
  %FMad11 = call float @dx.op.tertiary.f32(i32 46, float %FMad24, float %42, float %56), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad10 = call float @dx.op.tertiary.f32(i32 46, float %FMad21, float %47, float %FMad11), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad9 = call float @dx.op.tertiary.f32(i32 46, float %FMad18, float %52, float %FMad10), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %57 = fmul fast float %FMad27, %38, !dbg !223 ; line:155 col:17
  %FMad8 = call float @dx.op.tertiary.f32(i32 46, float %FMad24, float %43, float %57), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad7 = call float @dx.op.tertiary.f32(i32 46, float %FMad21, float %48, float %FMad8), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %FMad6 = call float @dx.op.tertiary.f32(i32 46, float %FMad18, float %53, float %FMad7), !dbg !223 ; line:155 col:17  ; FMad(a,b,c)
  %58 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !224 ; line:155 col:15
  call void @llvm.dbg.value(metadata float %FMad15, i64 0, metadata !205, metadata !213), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad12, i64 0, metadata !205, metadata !214), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad9, i64 0, metadata !205, metadata !217), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad6, i64 0, metadata !205, metadata !210), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  %59 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !225 ; line:156 col:19
  call void @llvm.dbg.value(metadata float %FMad27, i64 0, metadata !205, metadata !211), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad24, i64 0, metadata !205, metadata !212), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad21, i64 0, metadata !205, metadata !215), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"VS"
  %60 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 0), !dbg !226 ; line:157 col:63  ; CBufferLoadLegacy(handle,regIndex)
  %61 = extractvalue %dx.types.CBufRet.f32 %60, 0, !dbg !226 ; line:157 col:63
  %62 = extractvalue %dx.types.CBufRet.f32 %60, 1, !dbg !226 ; line:157 col:63
  %63 = extractvalue %dx.types.CBufRet.f32 %60, 2, !dbg !226 ; line:157 col:63
  %64 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 1), !dbg !226 ; line:157 col:63  ; CBufferLoadLegacy(handle,regIndex)
  %65 = extractvalue %dx.types.CBufRet.f32 %64, 0, !dbg !226 ; line:157 col:63
  %66 = extractvalue %dx.types.CBufRet.f32 %64, 1, !dbg !226 ; line:157 col:63
  %67 = extractvalue %dx.types.CBufRet.f32 %64, 2, !dbg !226 ; line:157 col:63
  %68 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gObjectConstants_cbuffer, i32 2), !dbg !226 ; line:157 col:63  ; CBufferLoadLegacy(handle,regIndex)
  %69 = extractvalue %dx.types.CBufRet.f32 %68, 0, !dbg !226 ; line:157 col:63
  %70 = extractvalue %dx.types.CBufRet.f32 %68, 1, !dbg !226 ; line:157 col:63
  %71 = extractvalue %dx.types.CBufRet.f32 %68, 2, !dbg !226 ; line:157 col:63
  %72 = fmul fast float %3, %61, !dbg !227 ; line:157 col:19
  %FMad5 = call float @dx.op.tertiary.f32(i32 46, float %4, float %65, float %72), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %FMad4 = call float @dx.op.tertiary.f32(i32 46, float %5, float %69, float %FMad5), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %73 = fmul fast float %3, %62, !dbg !227 ; line:157 col:19
  %FMad3 = call float @dx.op.tertiary.f32(i32 46, float %4, float %66, float %73), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %FMad2 = call float @dx.op.tertiary.f32(i32 46, float %5, float %70, float %FMad3), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %74 = fmul fast float %3, %63, !dbg !227 ; line:157 col:19
  %FMad1 = call float @dx.op.tertiary.f32(i32 46, float %4, float %67, float %74), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %FMad = call float @dx.op.tertiary.f32(i32 46, float %5, float %71, float %FMad1), !dbg !227 ; line:157 col:19  ; FMad(a,b,c)
  %75 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !228 ; line:157 col:17
  call void @llvm.dbg.value(metadata float %FMad4, i64 0, metadata !205, metadata !216), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 224, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad2, i64 0, metadata !205, metadata !229), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 256, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad, i64 0, metadata !205, metadata !230), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 288, 32) func:"VS"
  %76 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !231 ; line:158 col:13
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !205, metadata !206), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 320, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !205, metadata !208), !dbg !207 ; var:"vout" !DIExpression(DW_OP_bit_piece, 352, 32) func:"VS"
  %77 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !232 ; line:159 col:12
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %FMad15), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %FMad12), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %FMad9), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float %FMad6), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 0, float %FMad27), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 1, float %FMad24), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 2, float %FMad21), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 2, i32 0, i8 0, float %FMad4), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 2, i32 0, i8 1, float %FMad2), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 2, i32 0, i8 2, float %FMad), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 3, i32 0, i8 0, float %1), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 3, i32 0, i8 1, float %2), !dbg !232 ; line:159 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  %78 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !233 ; line:159 col:5
  ret void, !dbg !233 ; line:159 col:5
}

; Function Attrs: nounwind readnone
declare void @llvm.dbg.value(metadata, i64, metadata, metadata) #0

; Function Attrs: nounwind readnone
declare float @dx.op.loadInput.f32(i32, i32, i32, i8, i32) #0

; Function Attrs: nounwind
declare void @dx.op.storeOutput.f32(i32, i32, i32, i8, float) #1

; Function Attrs: nounwind readonly
declare %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32, %dx.types.Handle, i32) #2

; Function Attrs: nounwind readnone
declare float @dx.op.tertiary.f32(i32, float, float, float) #0

; Function Attrs: nounwind readonly
declare %dx.types.Handle @dx.op.createHandle(i32, i8, i32, i32, i1) #2

attributes #0 = { nounwind readnone }
attributes #1 = { nounwind }
attributes #2 = { nounwind readonly }

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!135, !136}
!llvm.ident = !{!137}
!dx.source.contents = !{!138}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!139}
!dx.source.args = !{!140}
!dx.version = !{!141}
!dx.valver = !{!142}
!dx.shaderModel = !{!143}
!dx.resources = !{!144}
!dx.typeAnnotations = !{!148, !182}
!dx.viewIdState = !{!185}
!dx.entryPoints = !{!186}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !31, globals: !61)
!1 = !DIFile(filename: "Assets\5CShaders\5CBasic.hlsl", directory: "")
!2 = !{}
!3 = !{!4, !16}
!4 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4", file: !1, baseType: !5)
!5 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 4>", file: !1, size: 128, align: 32, elements: !6, templateParams: !12)
!6 = !{!7, !9, !10, !11}
!7 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !5, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!8 = !DIBasicType(name: "float", size: 32, align: 32, encoding: DW_ATE_float)
!9 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !5, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!10 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !5, file: !1, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!11 = !DIDerivedType(tag: DW_TAG_member, name: "w", scope: !5, file: !1, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!12 = !{!13, !14}
!13 = !DITemplateTypeParameter(name: "element", type: !8)
!14 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 4)
!15 = !DIBasicType(name: "int", size: 32, align: 32, encoding: DW_ATE_signed)
!16 = !DIDerivedType(tag: DW_TAG_typedef, name: "float3x3", file: !1, line: 157, baseType: !17)
!17 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 3, 3>", file: !1, line: 157, size: 288, align: 32, elements: !18, templateParams: !28)
!18 = !{!19, !20, !21, !22, !23, !24, !25, !26, !27}
!19 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!20 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!21 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!22 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!23 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!24 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!25 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!26 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!27 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !17, file: !1, line: 157, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!28 = !{!13, !29, !30}
!29 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 3)
!30 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 3)
!31 = !{!32}
!32 = !DISubprogram(name: "VS", scope: !1, file: !1, line: 151, type: !33, isLocal: false, isDefinition: true, scopeLine: 152, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @VS)
!33 = !DISubroutineType(types: !34)
!34 = !{!35, !56}
!35 = !DICompositeType(tag: DW_TAG_structure_type, name: "VertexOut", file: !1, line: 60, size: 384, align: 32, elements: !36)
!36 = !{!37, !38, !47, !48}
!37 = !DIDerivedType(tag: DW_TAG_member, name: "posH", scope: !35, file: !1, line: 62, baseType: !4, size: 128, align: 32)
!38 = !DIDerivedType(tag: DW_TAG_member, name: "posWorld", scope: !35, file: !1, line: 63, baseType: !39, size: 96, align: 32, offset: 128)
!39 = !DIDerivedType(tag: DW_TAG_typedef, name: "float3", file: !1, baseType: !40)
!40 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 3>", file: !1, size: 96, align: 32, elements: !41, templateParams: !45)
!41 = !{!42, !43, !44}
!42 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !40, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!43 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !40, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!44 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !40, file: !1, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!45 = !{!13, !46}
!46 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 3)
!47 = !DIDerivedType(tag: DW_TAG_member, name: "normal", scope: !35, file: !1, line: 64, baseType: !39, size: 96, align: 32, offset: 224)
!48 = !DIDerivedType(tag: DW_TAG_member, name: "uv", scope: !35, file: !1, line: 65, baseType: !49, size: 64, align: 32, offset: 320)
!49 = !DIDerivedType(tag: DW_TAG_typedef, name: "float2", file: !1, baseType: !50)
!50 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 2>", file: !1, size: 64, align: 32, elements: !51, templateParams: !54)
!51 = !{!52, !53}
!52 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !50, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!53 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !50, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!54 = !{!13, !55}
!55 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 2)
!56 = !DICompositeType(tag: DW_TAG_structure_type, name: "VertexIn", file: !1, line: 53, size: 256, align: 32, elements: !57)
!57 = !{!58, !59, !60}
!58 = !DIDerivedType(tag: DW_TAG_member, name: "pos", scope: !56, file: !1, line: 55, baseType: !39, size: 96, align: 32)
!59 = !DIDerivedType(tag: DW_TAG_member, name: "normal", scope: !56, file: !1, line: 56, baseType: !39, size: 96, align: 32, offset: 96)
!60 = !DIDerivedType(tag: DW_TAG_member, name: "uv", scope: !56, file: !1, line: 57, baseType: !49, size: 64, align: 32, offset: 192)
!61 = !{!62, !91, !100}
!62 = !DIGlobalVariable(name: "gObjectConstants", linkageName: "\01?gObjectConstants@@3U?$ConstantBuffer@UObjectConstants@@@@A", scope: !0, file: !1, line: 68, type: !63, isLocal: false, isDefinition: true)
!63 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<ObjectConstants>", file: !1, line: 68, size: 32, align: 32, elements: !2, templateParams: !64)
!64 = !{!65}
!65 = !DITemplateTypeParameter(name: "T", type: !66)
!66 = !DICompositeType(tag: DW_TAG_structure_type, name: "ObjectConstants", file: !1, line: 20, size: 512, align: 32, elements: !67)
!67 = !{!68}
!68 = !DIDerivedType(tag: DW_TAG_member, name: "world", scope: !66, file: !1, line: 22, baseType: !69, size: 512, align: 32)
!69 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 68, baseType: !70)
!70 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 68, size: 512, align: 32, elements: !71, templateParams: !88)
!71 = !{!72, !73, !74, !75, !76, !77, !78, !79, !80, !81, !82, !83, !84, !85, !86, !87}
!72 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!73 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!74 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!75 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!76 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!77 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!78 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!79 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!80 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!81 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!82 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!83 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!84 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!85 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!86 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!87 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !70, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!88 = !{!13, !89, !90}
!89 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!90 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!91 = !DIGlobalVariable(name: "gMaterial", linkageName: "\01?gMaterial@@3U?$ConstantBuffer@UMaterial@@@@A", scope: !0, file: !1, line: 69, type: !92, isLocal: false, isDefinition: true)
!92 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<Material>", file: !1, line: 69, size: 32, align: 32, elements: !2, templateParams: !93)
!93 = !{!94}
!94 = !DITemplateTypeParameter(name: "T", type: !95)
!95 = !DICompositeType(tag: DW_TAG_structure_type, name: "Material", file: !1, line: 25, size: 256, align: 32, elements: !96)
!96 = !{!97, !98, !99}
!97 = !DIDerivedType(tag: DW_TAG_member, name: "diffuseAlbedo", scope: !95, file: !1, line: 27, baseType: !4, size: 128, align: 32)
!98 = !DIDerivedType(tag: DW_TAG_member, name: "fresnelR0", scope: !95, file: !1, line: 28, baseType: !39, size: 96, align: 32, offset: 128)
!99 = !DIDerivedType(tag: DW_TAG_member, name: "roughness", scope: !95, file: !1, line: 29, baseType: !8, size: 32, align: 32, offset: 224)
!100 = !DIGlobalVariable(name: "gFrameConstants", linkageName: "\01?gFrameConstants@@3U?$ConstantBuffer@UFrameConstants@@@@A", scope: !0, file: !1, line: 70, type: !101, isLocal: false, isDefinition: true)
!101 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<FrameConstants>", file: !1, line: 70, size: 32, align: 32, elements: !2, templateParams: !102)
!102 = !{!103}
!103 = !DITemplateTypeParameter(name: "T", type: !104)
!104 = !DICompositeType(tag: DW_TAG_structure_type, name: "FrameConstants", file: !1, line: 32, size: 11808, align: 32, elements: !105)
!105 = !{!106, !107, !108, !109, !110, !111, !112, !113, !114, !115, !116, !117, !118, !119, !120, !134}
!106 = !DIDerivedType(tag: DW_TAG_member, name: "view", scope: !104, file: !1, line: 34, baseType: !69, size: 512, align: 32)
!107 = !DIDerivedType(tag: DW_TAG_member, name: "invView", scope: !104, file: !1, line: 35, baseType: !69, size: 512, align: 32, offset: 512)
!108 = !DIDerivedType(tag: DW_TAG_member, name: "proj", scope: !104, file: !1, line: 36, baseType: !69, size: 512, align: 32, offset: 1024)
!109 = !DIDerivedType(tag: DW_TAG_member, name: "invProj", scope: !104, file: !1, line: 37, baseType: !69, size: 512, align: 32, offset: 1536)
!110 = !DIDerivedType(tag: DW_TAG_member, name: "viewProj", scope: !104, file: !1, line: 38, baseType: !69, size: 512, align: 32, offset: 2048)
!111 = !DIDerivedType(tag: DW_TAG_member, name: "invViewProj", scope: !104, file: !1, line: 39, baseType: !69, size: 512, align: 32, offset: 2560)
!112 = !DIDerivedType(tag: DW_TAG_member, name: "viewPos", scope: !104, file: !1, line: 40, baseType: !4, size: 128, align: 32, offset: 3072)
!113 = !DIDerivedType(tag: DW_TAG_member, name: "renderTargetSize", scope: !104, file: !1, line: 41, baseType: !49, size: 64, align: 32, offset: 3200)
!114 = !DIDerivedType(tag: DW_TAG_member, name: "invRenderTargetSize", scope: !104, file: !1, line: 42, baseType: !49, size: 64, align: 32, offset: 3264)
!115 = !DIDerivedType(tag: DW_TAG_member, name: "nearZ", scope: !104, file: !1, line: 43, baseType: !8, size: 32, align: 32, offset: 3328)
!116 = !DIDerivedType(tag: DW_TAG_member, name: "farZ", scope: !104, file: !1, line: 44, baseType: !8, size: 32, align: 32, offset: 3360)
!117 = !DIDerivedType(tag: DW_TAG_member, name: "totalTime", scope: !104, file: !1, line: 45, baseType: !8, size: 32, align: 32, offset: 3392)
!118 = !DIDerivedType(tag: DW_TAG_member, name: "deltaTime", scope: !104, file: !1, line: 46, baseType: !8, size: 32, align: 32, offset: 3424)
!119 = !DIDerivedType(tag: DW_TAG_member, name: "ambientLight", scope: !104, file: !1, line: 47, baseType: !4, size: 128, align: 32, offset: 3456)
!120 = !DIDerivedType(tag: DW_TAG_member, name: "lights", scope: !104, file: !1, line: 48, baseType: !121, size: 8192, align: 32, offset: 3584)
!121 = !DICompositeType(tag: DW_TAG_array_type, baseType: !122, size: 8192, align: 32, elements: !132)
!122 = !DICompositeType(tag: DW_TAG_structure_type, name: "Light", file: !1, line: 8, size: 512, align: 32, elements: !123)
!123 = !{!124, !125, !126, !127, !128, !129, !130, !131}
!124 = !DIDerivedType(tag: DW_TAG_member, name: "type", scope: !122, file: !1, line: 10, baseType: !15, size: 32, align: 32)
!125 = !DIDerivedType(tag: DW_TAG_member, name: "pad", scope: !122, file: !1, line: 11, baseType: !39, size: 96, align: 32, offset: 32)
!126 = !DIDerivedType(tag: DW_TAG_member, name: "strength", scope: !122, file: !1, line: 12, baseType: !39, size: 96, align: 32, offset: 128)
!127 = !DIDerivedType(tag: DW_TAG_member, name: "falloffStart", scope: !122, file: !1, line: 13, baseType: !8, size: 32, align: 32, offset: 224)
!128 = !DIDerivedType(tag: DW_TAG_member, name: "direction", scope: !122, file: !1, line: 14, baseType: !39, size: 96, align: 32, offset: 256)
!129 = !DIDerivedType(tag: DW_TAG_member, name: "falloffEnd", scope: !122, file: !1, line: 15, baseType: !8, size: 32, align: 32, offset: 352)
!130 = !DIDerivedType(tag: DW_TAG_member, name: "position", scope: !122, file: !1, line: 16, baseType: !39, size: 96, align: 32, offset: 384)
!131 = !DIDerivedType(tag: DW_TAG_member, name: "spotlightPower", scope: !122, file: !1, line: 17, baseType: !8, size: 32, align: 32, offset: 480)
!132 = !{!133}
!133 = !DISubrange(count: 16)
!134 = !DIDerivedType(tag: DW_TAG_member, name: "numLights", scope: !104, file: !1, line: 49, baseType: !15, size: 32, align: 32, offset: 11776)
!135 = !{i32 2, !"Dwarf Version", i32 4}
!136 = !{i32 2, !"Debug Info Version", i32 3}
!137 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!138 = !{!"Assets\5CShaders\5CBasic.hlsl", !"#pragma pack_matrix(row_major)\0D\0A\0D\0A#define MAX_LIGHTS 16\0D\0A\0D\0A#define LIGHT_TYPE_DIRECTIONAL 0\0D\0A#define LIGHT_TYPE_POINT 1\0D\0A\0D\0Astruct Light\0D\0A{\0D\0A    int type;\0D\0A    float3 pad;\0D\0A    float3 strength;\0D\0A    float falloffStart;\0D\0A    float3 direction;\0D\0A    float falloffEnd;\0D\0A    float3 position;\0D\0A    float spotlightPower;\0D\0A};\0D\0A\0D\0Astruct ObjectConstants\0D\0A{\0D\0A    float4x4 world;\0D\0A};\0D\0A\0D\0Astruct Material\0D\0A{\0D\0A    float4 diffuseAlbedo;\0D\0A    float3 fresnelR0;\0D\0A    float roughness;\0D\0A};\0D\0A\0D\0Astruct FrameConstants\0D\0A{\0D\0A    float4x4 view;\0D\0A    float4x4 invView;\0D\0A    float4x4 proj;\0D\0A    float4x4 invProj;\0D\0A    float4x4 viewProj;\0D\0A    float4x4 invViewProj;\0D\0A    float4 viewPos;\0D\0A    float2 renderTargetSize;\0D\0A    float2 invRenderTargetSize;\0D\0A    float nearZ;\0D\0A    float farZ;\0D\0A    float totalTime;\0D\0A    float deltaTime;\0D\0A    float4 ambientLight;\0D\0A    Light lights[MAX_LIGHTS];\0D\0A    int numLights;\0D\0A};\0D\0A\0D\0A\0D\0Astruct VertexIn\0D\0A{\0D\0A    float3 pos : POSITION;\0D\0A    float3 normal : NORMAL;\0D\0A    float2 uv : UV;\0D\0A};\0D\0A\0D\0Astruct VertexOut\0D\0A{\0D\0A    float4 posH : SV_POSITION;\0D\0A    float3 posWorld : TEXCOORD0;\0D\0A    float3 normal : TEXCOORD1;\0D\0A    float2 uv : TEXCOORD2;\0D\0A};\0D\0A\0D\0AConstantBuffer<ObjectConstants> gObjectConstants : register(b0);\0D\0AConstantBuffer<Material> gMaterial : register(b1);\0D\0AConstantBuffer<FrameConstants> gFrameConstants : register(b2);\0D\0A\0D\0Afloat CalculateAttenuation(float distance, float falloffStart, float falloffEnd)\0D\0A{\0D\0A    return saturate((falloffEnd - distance) / (falloffEnd - falloffStart));\0D\0A}\0D\0A\0D\0Afloat3 SchlickFresnel(float3 r0, float3 normal, float3 lightDir)\0D\0A{\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float t = 1.0f - cosTheta;\0D\0A    return r0 + (1.0f - r0) * (t * t * t * t * t);\0D\0A}\0D\0A\0D\0Afloat3 ToonDiffuse(float3 diffuse)\0D\0A{\0D\0A    float3 result;\0D\0A    for (int i = 0; i < 3; i++)\0D\0A    {\0D\0A        if (diffuse[i] <= 0.0f)\0D\0A            result[i] = 0.4f;\0D\0A        else if (diffuse[i] <= 0.5)\0D\0A            result[i] = 0.6f;\0D\0A        else\0D\0A            result[i] = 1.0f;\0D\0A    }\0D\0A    return result;\0D\0A}\0D\0A\0D\0Afloat3 ToonSpecular(float3 specular)\0D\0A{\0D\0A    float3 result;\0D\0A    for (int i = 0; i < 3; i++)\0D\0A    {\0D\0A        if (specular[i] <= 0.1f)\0D\0A            result[i] = 0.0f;\0D\0A        else if (specular[i] <= 0.8f)\0D\0A            result[i] = 0.5f;\0D\0A        else\0D\0A            result[i] = 0.8f;\0D\0A    }\0D\0A    return result;\0D\0A}\0D\0A\0D\0Afloat3 BlinnPhong(float3 lightStrength, float3 lightDir, float3 normal, float3 toEye, Material mat)\0D\0A{\0D\0A    const float m = (1.0f - mat.roughness) * 256.0f;\0D\0A    float3 halfVec = normalize(toEye + lightDir);\0D\0A    float cosH = saturate(dot(normal, halfVec));\0D\0A\0D\0A    float roughnessFactor = (m + 8.0f) / 8.0f * pow(cosH, m);\0D\0A    float3 fresnelFactor = SchlickFresnel(mat.fresnelR0, normal, lightDir);\0D\0A    float3 specularAlbedo = roughnessFactor * fresnelFactor;\0D\0A    specularAlbedo = specularAlbedo / (specularAlbedo + 1.0f);\0D\0A\0D\0A    return (ToonDiffuse(mat.diffuseAlbedo.rgb) + ToonSpecular(specularAlbedo)) * lightStrength;\0D\0A}\0D\0A\0D\0Afloat3 ComputeDirectionalLight(Light light, Material material, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightDir = -light.direction;\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0Afloat3 ComputePointLight(Light light, Material material, float3 pos, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightVec = light.position - pos;\0D\0A    float distance = length(lightVec);\0D\0A\0D\0A    if (distance > light.falloffEnd)\0D\0A        return 0.0f;\0D\0A\0D\0A    float attenuation = CalculateAttenuation(distance, light.falloffStart, light.falloffEnd);\0D\0A    float3 lightDir = normalize(lightVec);\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * attenuation * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0AVertexOut VS(VertexIn vin)\0D\0A{\0D\0A    VertexOut vout;\0D\0A    float4 posWorld = mul(float4(vin.pos, 1.0f), gObjectConstants.world);\0D\0A    vout.posH = mul(posWorld, gFrameConstants.viewProj);\0D\0A    vout.posWorld = posWorld.xyz;\0D\0A    vout.normal = mul(vin.normal, (float3x3) gObjectConstants.world);\0D\0A    vout.uv = vin.uv;\0D\0A    return vout;\0D\0A}\0D\0A\0D\0Afloat4 PS(VertexOut vout) : SV_TARGET\0D\0A{\0D\0A    float3 color = gFrameConstants.ambientLight.xyz * gMaterial.diffuseAlbedo.xyz;\0D\0A    float3 normal = normalize(vout.normal);\0D\0A    float3 toEye = gFrameConstants.viewPos.xyz - vout.posWorld;\0D\0A    for (int i = 0; i < gFrameConstants.numLights; i++)\0D\0A    {\0D\0A        Light light = gFrameConstants.lights[i];\0D\0A        switch (gFrameConstants.lights[i].type) \0D\0A        {\0D\0A        case LIGHT_TYPE_DIRECTIONAL:\0D\0A            color += ComputeDirectionalLight(light, gMaterial, normal, toEye);\0D\0A            break;\0D\0A        case LIGHT_TYPE_POINT:\0D\0A            color += ComputePointLight(light, gMaterial, vout.posWorld, normal, toEye);\0D\0A            break;\0D\0A        default:\0D\0A            break;\0D\0A        }\0D\0A    }\0D\0A    return float4(color, 1.0f);\0D\0A    //  return float4(0.0f, vout.uv.y, 0.0f, 1.0f);\0D\0A}\0D\0A"}
!139 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!140 = !{!"-E", !"VS", !"-T", !"vs_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_vs.cso", !"-Qembed_debug"}
!141 = !{i32 1, i32 0}
!142 = !{i32 1, i32 8}
!143 = !{!"vs", i32 6, i32 0}
!144 = !{null, null, !145, null}
!145 = !{!146, !147}
!146 = !{i32 0, %hostlayout.gObjectConstants* undef, !"gObjectConstants", i32 0, i32 0, i32 1, i32 64, null}
!147 = !{i32 1, %hostlayout.gFrameConstants* undef, !"gFrameConstants", i32 0, i32 2, i32 1, i32 1476, null}
!148 = !{i32 0, %struct.Light undef, !149, %hostlayout.struct.ObjectConstants undef, !158, %hostlayout.gObjectConstants undef, !161, %hostlayout.struct.FrameConstants undef, !163, %hostlayout.gFrameConstants undef, !180}
!149 = !{i32 64, !150, !151, !152, !153, !154, !155, !156, !157}
!150 = !{i32 6, !"type", i32 3, i32 0, i32 7, i32 4}
!151 = !{i32 6, !"pad", i32 3, i32 4, i32 7, i32 9}
!152 = !{i32 6, !"strength", i32 3, i32 16, i32 7, i32 9}
!153 = !{i32 6, !"falloffStart", i32 3, i32 28, i32 7, i32 9}
!154 = !{i32 6, !"direction", i32 3, i32 32, i32 7, i32 9}
!155 = !{i32 6, !"falloffEnd", i32 3, i32 44, i32 7, i32 9}
!156 = !{i32 6, !"position", i32 3, i32 48, i32 7, i32 9}
!157 = !{i32 6, !"spotlightPower", i32 3, i32 60, i32 7, i32 9}
!158 = !{i32 64, !159}
!159 = !{i32 6, !"world", i32 2, !160, i32 3, i32 0, i32 7, i32 9}
!160 = !{i32 4, i32 4, i32 1}
!161 = !{i32 64, !162}
!162 = !{i32 6, !"gObjectConstants", i32 3, i32 0}
!163 = !{i32 1476, !164, !165, !166, !167, !168, !169, !170, !171, !172, !173, !174, !175, !176, !177, !178, !179}
!164 = !{i32 6, !"view", i32 2, !160, i32 3, i32 0, i32 7, i32 9}
!165 = !{i32 6, !"invView", i32 2, !160, i32 3, i32 64, i32 7, i32 9}
!166 = !{i32 6, !"proj", i32 2, !160, i32 3, i32 128, i32 7, i32 9}
!167 = !{i32 6, !"invProj", i32 2, !160, i32 3, i32 192, i32 7, i32 9}
!168 = !{i32 6, !"viewProj", i32 2, !160, i32 3, i32 256, i32 7, i32 9}
!169 = !{i32 6, !"invViewProj", i32 2, !160, i32 3, i32 320, i32 7, i32 9}
!170 = !{i32 6, !"viewPos", i32 3, i32 384, i32 7, i32 9}
!171 = !{i32 6, !"renderTargetSize", i32 3, i32 400, i32 7, i32 9}
!172 = !{i32 6, !"invRenderTargetSize", i32 3, i32 408, i32 7, i32 9}
!173 = !{i32 6, !"nearZ", i32 3, i32 416, i32 7, i32 9}
!174 = !{i32 6, !"farZ", i32 3, i32 420, i32 7, i32 9}
!175 = !{i32 6, !"totalTime", i32 3, i32 424, i32 7, i32 9}
!176 = !{i32 6, !"deltaTime", i32 3, i32 428, i32 7, i32 9}
!177 = !{i32 6, !"ambientLight", i32 3, i32 432, i32 7, i32 9}
!178 = !{i32 6, !"lights", i32 3, i32 448}
!179 = !{i32 6, !"numLights", i32 3, i32 1472, i32 7, i32 4}
!180 = !{i32 1476, !181}
!181 = !{i32 6, !"gFrameConstants", i32 3, i32 0}
!182 = !{i32 1, void ()* @VS, !183}
!183 = !{!184}
!184 = !{i32 0, !2, !2}
!185 = !{[12 x i32] [i32 10, i32 14, i32 127, i32 127, i32 127, i32 0, i32 1792, i32 1792, i32 1792, i32 0, i32 4096, i32 8192]}
!186 = !{void ()* @VS, !"VS", !187, !144, !203}
!187 = !{!188, !195, null}
!188 = !{!189, !192, !193}
!189 = !{i32 0, !"POSITION", i8 9, i8 0, !190, i8 0, i32 1, i8 3, i32 0, i8 0, !191}
!190 = !{i32 0}
!191 = !{i32 3, i32 7}
!192 = !{i32 1, !"NORMAL", i8 9, i8 0, !190, i8 0, i32 1, i8 3, i32 1, i8 0, !191}
!193 = !{i32 2, !"UV", i8 9, i8 0, !190, i8 0, i32 1, i8 2, i32 2, i8 0, !194}
!194 = !{i32 3, i32 3}
!195 = !{!196, !198, !199, !201}
!196 = !{i32 0, !"SV_Position", i8 9, i8 3, !190, i8 4, i32 1, i8 4, i32 0, i8 0, !197}
!197 = !{i32 3, i32 15}
!198 = !{i32 1, !"TEXCOORD", i8 9, i8 0, !190, i8 2, i32 1, i8 3, i32 1, i8 0, !191}
!199 = !{i32 2, !"TEXCOORD", i8 9, i8 0, !200, i8 2, i32 1, i8 3, i32 2, i8 0, !191}
!200 = !{i32 1}
!201 = !{i32 3, !"TEXCOORD", i8 9, i8 0, !202, i8 2, i32 1, i8 2, i32 3, i8 0, !194}
!202 = !{i32 2}
!203 = !{i32 0, i64 1}
!204 = !DILocation(line: 151, column: 23, scope: !32)
!205 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "vout", scope: !32, file: !1, line: 153, type: !35)
!206 = !DIExpression(DW_OP_bit_piece, 320, 32)
!207 = !DILocation(line: 153, column: 15, scope: !32)
!208 = !DIExpression(DW_OP_bit_piece, 352, 32)
!209 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "vin", arg: 1, scope: !32, file: !1, line: 151, type: !56)
!210 = !DIExpression(DW_OP_bit_piece, 96, 32)
!211 = !DIExpression(DW_OP_bit_piece, 128, 32)
!212 = !DIExpression(DW_OP_bit_piece, 160, 32)
!213 = !DIExpression(DW_OP_bit_piece, 0, 32)
!214 = !DIExpression(DW_OP_bit_piece, 32, 32)
!215 = !DIExpression(DW_OP_bit_piece, 192, 32)
!216 = !DIExpression(DW_OP_bit_piece, 224, 32)
!217 = !DIExpression(DW_OP_bit_piece, 64, 32)
!218 = !DILocation(line: 154, column: 67, scope: !32)
!219 = !DILocation(line: 154, column: 23, scope: !32)
!220 = !DILocation(line: 154, column: 12, scope: !32)
!221 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "posWorld", scope: !32, file: !1, line: 154, type: !4)
!222 = !DILocation(line: 155, column: 47, scope: !32)
!223 = !DILocation(line: 155, column: 17, scope: !32)
!224 = !DILocation(line: 155, column: 15, scope: !32)
!225 = !DILocation(line: 156, column: 19, scope: !32)
!226 = !DILocation(line: 157, column: 63, scope: !32)
!227 = !DILocation(line: 157, column: 19, scope: !32)
!228 = !DILocation(line: 157, column: 17, scope: !32)
!229 = !DIExpression(DW_OP_bit_piece, 256, 32)
!230 = !DIExpression(DW_OP_bit_piece, 288, 32)
!231 = !DILocation(line: 158, column: 13, scope: !32)
!232 = !DILocation(line: 159, column: 12, scope: !32)
!233 = !DILocation(line: 159, column: 5, scope: !32)
