;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float       
; TEXCOORD                 0   xyz         1     NONE   float   xyz 
; TEXCOORD                 1   xyz         2     NONE   float   xyz 
; TEXCOORD                 2   xy          3     NONE   float       
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Target                0   xyzw        0   TARGET   float   xyzw
;
; shader debug name: 3698edc81f28e2eafd35e47c58787305.pdb
; shader hash: 3698edc81f28e2eafd35e47c58787305
;
; Pipeline Runtime Information: 
;
;PSVRuntimeInfo:
; Pixel Shader
; DepthOutput=0
; SampleFrequency=0
; MinimumExpectedWaveLaneCount: 0
; MaximumExpectedWaveLaneCount: 4294967295
; UsesViewID: false
; SigInputElements: 4
; SigOutputElements: 1
; SigPatchConstOrPrimElements: 0
; SigInputVectors: 4
; SigOutputVectors[0]: 1
; SigOutputVectors[1]: 0
; SigOutputVectors[2]: 0
; SigOutputVectors[3]: 0
; EntryFunctionName: PS
;
;
; Input signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; SV_Position              0          noperspective       
; TEXCOORD                 0                 linear       
; TEXCOORD                 1                 linear       
; TEXCOORD                 2                 linear       
;
; Output signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; SV_Target                0                              
;
; Buffer Definitions:
;
; cbuffer gMaterial
; {
;
;   struct gMaterial
;   {
;
;       struct struct.Material
;       {
;
;           float4 diffuseAlbedo;                     ; Offset:    0
;           float3 fresnelR0;                         ; Offset:   16
;           float roughness;                          ; Offset:   28
;       
;       } gMaterial;                                  ; Offset:    0
;
;   
;   } gMaterial;                                      ; Offset:    0 Size:    32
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
; gMaterial                         cbuffer      NA          NA     CB0            cb1     1
; gFrameConstants                   cbuffer      NA          NA     CB1            cb2     1
;
;
; ViewId state:
;
; Number of inputs: 14, outputs: 4
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 4, 5, 6, 8, 9, 10 }
;   output 1 depends on inputs: { 4, 5, 6, 8, 9, 10 }
;   output 2 depends on inputs: { 4, 5, 6, 8, 9, 10 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

%dx.types.Handle = type { i8* }
%dx.types.CBufRet.f32 = type { float, float, float, float }
%dx.types.CBufRet.i32 = type { i32, i32, i32, i32 }
%gMaterial = type { %struct.Material }
%struct.Material = type { <4 x float>, <3 x float>, float }
%hostlayout.gFrameConstants = type { %hostlayout.struct.FrameConstants }
%hostlayout.struct.FrameConstants = type { [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], <4 x float>, <2 x float>, <2 x float>, float, float, float, float, <4 x float>, [16 x %struct.Light], i32 }
%struct.Light = type { i32, <3 x float>, <3 x float>, float, <3 x float>, float, <3 x float>, float }

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

; Function Attrs: nounwind readnone
declare void @llvm.dbg.declare(metadata, metadata, metadata) #0

define void @PS() {
  %gFrameConstants_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 1, i32 2, i1 false)  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %gMaterial_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 0, i32 1, i1 false)  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 0, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !202, metadata !203), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 224, 32) func:"PS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 1, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !202, metadata !205), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 256, 32) func:"PS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 2, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !202, metadata !206), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 288, 32) func:"PS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !207, metadata !208), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  %5 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !207, metadata !215), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  %6 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !207, metadata !216), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %7 = alloca [3 x float], align 4
  %8 = alloca [3 x float], align 4
  %9 = alloca [3 x float], align 4
  %10 = alloca [3 x float], align 4
  %11 = alloca [3 x float], align 4
  %12 = alloca [3 x float], align 4
  %13 = alloca [3 x float], align 4
  %14 = alloca [3 x float], align 4
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !202, metadata !203), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 224, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !202, metadata !205), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 256, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !202, metadata !206), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 288, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !202, metadata !217), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !202, metadata !218), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !202, metadata !219), !dbg !204 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"PS"
  %15 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 27), !dbg !220 ; line:164 col:20  ; CBufferLoadLegacy(handle,regIndex)
  %16 = extractvalue %dx.types.CBufRet.f32 %15, 0, !dbg !220 ; line:164 col:20
  %17 = extractvalue %dx.types.CBufRet.f32 %15, 1, !dbg !220 ; line:164 col:20
  %18 = extractvalue %dx.types.CBufRet.f32 %15, 2, !dbg !220 ; line:164 col:20
  %19 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !221 ; line:164 col:55  ; CBufferLoadLegacy(handle,regIndex)
  %20 = extractvalue %dx.types.CBufRet.f32 %19, 0, !dbg !221 ; line:164 col:55
  %21 = extractvalue %dx.types.CBufRet.f32 %19, 1, !dbg !221 ; line:164 col:55
  %22 = extractvalue %dx.types.CBufRet.f32 %19, 2, !dbg !221 ; line:164 col:55
  %.i0 = fmul fast float %16, %20, !dbg !222 ; line:164 col:53
  %.i1 = fmul fast float %17, %21, !dbg !222 ; line:164 col:53
  %.i2 = fmul fast float %18, %22, !dbg !222 ; line:164 col:53
  %23 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !223 ; line:164 col:12
  call void @llvm.dbg.value(metadata float %.i0, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i1, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i2, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %24 = call float @dx.op.dot3.f32(i32 55, float %1, float %2, float %3, float %1, float %2, float %3), !dbg !225 ; line:165 col:21  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt7 = call float @dx.op.unary.f32(i32 25, float %24), !dbg !225 ; line:165 col:21  ; Rsqrt(value)
  %.i016 = fmul fast float %1, %Rsqrt7, !dbg !225 ; line:165 col:21
  %.i117 = fmul fast float %2, %Rsqrt7, !dbg !225 ; line:165 col:21
  %.i218 = fmul fast float %3, %Rsqrt7, !dbg !225 ; line:165 col:21
  %25 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !226 ; line:165 col:12
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !227, metadata !208), !dbg !226 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !227, metadata !215), !dbg !226 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !227, metadata !216), !dbg !226 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %26 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 24), !dbg !228 ; line:166 col:20  ; CBufferLoadLegacy(handle,regIndex)
  %27 = extractvalue %dx.types.CBufRet.f32 %26, 0, !dbg !228 ; line:166 col:20
  %28 = extractvalue %dx.types.CBufRet.f32 %26, 1, !dbg !228 ; line:166 col:20
  %29 = extractvalue %dx.types.CBufRet.f32 %26, 2, !dbg !228 ; line:166 col:20
  %.i019 = fsub fast float %27, %4, !dbg !229 ; line:166 col:48
  %.i120 = fsub fast float %28, %5, !dbg !229 ; line:166 col:48
  %.i221 = fsub fast float %29, %6, !dbg !229 ; line:166 col:48
  %30 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !230 ; line:166 col:12
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !231, metadata !208), !dbg !230 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i120, i64 0, metadata !231, metadata !215), !dbg !230 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i221, i64 0, metadata !231, metadata !216), !dbg !230 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %31 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !232 ; line:167 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !233, metadata !234), !dbg !232 ; var:"i" !DIExpression() func:"PS"
  call void @llvm.dbg.declare(metadata [3 x float]* %11, metadata !235, metadata !234), !dbg !236 ; var:"specular" !DIExpression() func:"ToonSpecular"
  call void @llvm.dbg.declare(metadata [3 x float]* %12, metadata !240, metadata !234), !dbg !241 ; var:"result" !DIExpression() func:"ToonSpecular"
  call void @llvm.dbg.declare(metadata [3 x float]* %13, metadata !242, metadata !234), !dbg !243 ; var:"diffuse" !DIExpression() func:"ToonDiffuse"
  call void @llvm.dbg.declare(metadata [3 x float]* %14, metadata !245, metadata !234), !dbg !246 ; var:"result" !DIExpression() func:"ToonDiffuse"
  call void @llvm.dbg.declare(metadata [3 x float]* %7, metadata !235, metadata !234), !dbg !247 ; var:"specular" !DIExpression() func:"ToonSpecular"
  call void @llvm.dbg.declare(metadata [3 x float]* %8, metadata !240, metadata !234), !dbg !250 ; var:"result" !DIExpression() func:"ToonSpecular"
  call void @llvm.dbg.declare(metadata [3 x float]* %9, metadata !242, metadata !234), !dbg !251 ; var:"diffuse" !DIExpression() func:"ToonDiffuse"
  call void @llvm.dbg.declare(metadata [3 x float]* %10, metadata !245, metadata !234), !dbg !253 ; var:"result" !DIExpression() func:"ToonDiffuse"
  %32 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 92), !dbg !254 ; line:167 col:41  ; CBufferLoadLegacy(handle,regIndex)
  %33 = extractvalue %dx.types.CBufRet.i32 %32, 0, !dbg !254 ; line:167 col:41
  %34 = icmp slt i32 0, %33, !dbg !255 ; line:167 col:23
  br i1 %34, label %.lr.ph4, label %344, !dbg !256 ; line:167 col:5

.lr.ph4:                                          ; preds = %0
  br label %35, !dbg !256 ; line:167 col:5

; <label>:35                                      ; preds = %336, %.lr.ph4
  %color.0.i0 = phi float [ %.i0, %.lr.ph4 ], [ %color.1.i0, %336 ]
  %color.0.i1 = phi float [ %.i1, %.lr.ph4 ], [ %color.1.i1, %336 ]
  %color.0.i2 = phi float [ %.i2, %.lr.ph4 ], [ %color.1.i2, %336 ]
  %i.0 = phi i32 [ 0, %.lr.ph4 ], [ %337, %336 ]
  call void @llvm.dbg.value(metadata i32 %i.0, i64 0, metadata !233, metadata !234), !dbg !232 ; var:"i" !DIExpression() func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i0, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i1, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i2, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %36 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !257 ; line:169 col:23
  %37 = mul i32 %i.0, 4, !dbg !258 ; line:170 col:43
  %38 = add i32 28, %37, !dbg !258 ; line:170 col:43
  %39 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %38), !dbg !258 ; line:170 col:43  ; CBufferLoadLegacy(handle,regIndex)
  %40 = extractvalue %dx.types.CBufRet.i32 %39, 0, !dbg !258 ; line:170 col:43
  switch i32 %40, label %334 [
    i32 0, label %41
    i32 1, label %171
  ], !dbg !259 ; line:170 col:9

; <label>:41                                      ; preds = %35
  %42 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !260 ; line:173 col:53
  %43 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !261 ; line:173 col:22
  %44 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !261 ; line:173 col:22
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !262, metadata !208), !dbg !263 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i120, i64 0, metadata !262, metadata !215), !dbg !263 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i221, i64 0, metadata !262, metadata !216), !dbg !263 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !264, metadata !208), !dbg !265 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !264, metadata !215), !dbg !265 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !264, metadata !216), !dbg !265 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %45 = mul i32 %i.0, 4, !dbg !266 ; line:130 col:30
  %46 = add i32 28, %45, !dbg !266 ; line:130 col:30
  %47 = add i32 %46, 2, !dbg !266 ; line:130 col:30
  %48 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %47), !dbg !266 ; line:130 col:30  ; CBufferLoadLegacy(handle,regIndex)
  %49 = extractvalue %dx.types.CBufRet.f32 %48, 0, !dbg !266 ; line:130 col:30
  %50 = extractvalue %dx.types.CBufRet.f32 %48, 1, !dbg !266 ; line:130 col:30
  %51 = extractvalue %dx.types.CBufRet.f32 %48, 2, !dbg !266 ; line:130 col:30
  %.i023 = fsub fast float -0.000000e+00, %49, !dbg !267 ; line:130 col:23
  %.i125 = fsub fast float -0.000000e+00, %50, !dbg !267 ; line:130 col:23
  %.i227 = fsub fast float -0.000000e+00, %51, !dbg !267 ; line:130 col:23
  %52 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !268 ; line:130 col:12
  call void @llvm.dbg.value(metadata float %.i023, i64 0, metadata !269, metadata !208), !dbg !268 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i125, i64 0, metadata !269, metadata !215), !dbg !268 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i227, i64 0, metadata !269, metadata !216), !dbg !268 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %53 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i023, float %.i125, float %.i227), !dbg !270 ; line:131 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate13 = call float @dx.op.unary.f32(i32 7, float %53), !dbg !271 ; line:131 col:22  ; Saturate(value)
  %54 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !272 ; line:131 col:11
  call void @llvm.dbg.value(metadata float %Saturate13, i64 0, metadata !273, metadata !234), !dbg !272 ; var:"cosTheta" !DIExpression() func:"ComputeDirectionalLight"
  %55 = mul i32 %i.0, 4, !dbg !274 ; line:132 col:45
  %56 = add i32 28, %55, !dbg !274 ; line:132 col:45
  %57 = add i32 %56, 1, !dbg !274 ; line:132 col:45
  %58 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %57), !dbg !274 ; line:132 col:45  ; CBufferLoadLegacy(handle,regIndex)
  %59 = extractvalue %dx.types.CBufRet.f32 %58, 0, !dbg !274 ; line:132 col:45
  %60 = extractvalue %dx.types.CBufRet.f32 %58, 1, !dbg !274 ; line:132 col:45
  %61 = extractvalue %dx.types.CBufRet.f32 %58, 2, !dbg !274 ; line:132 col:45
  %.i028 = fmul fast float %Saturate13, %59, !dbg !275 ; line:132 col:37
  %.i129 = fmul fast float %Saturate13, %60, !dbg !275 ; line:132 col:37
  %.i230 = fmul fast float %Saturate13, %61, !dbg !275 ; line:132 col:37
  %62 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !276 ; line:132 col:12
  call void @llvm.dbg.value(metadata float %.i028, i64 0, metadata !277, metadata !208), !dbg !276 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i129, i64 0, metadata !277, metadata !215), !dbg !276 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i230, i64 0, metadata !277, metadata !216), !dbg !276 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %63 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !278 ; line:133 col:12
  %64 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !278 ; line:133 col:12
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !279, metadata !208), !dbg !280 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i120, i64 0, metadata !279, metadata !215), !dbg !280 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i221, i64 0, metadata !279, metadata !216), !dbg !280 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !281, metadata !208), !dbg !282 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !281, metadata !215), !dbg !282 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !281, metadata !216), !dbg !282 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i023, i64 0, metadata !283, metadata !208), !dbg !284 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i125, i64 0, metadata !283, metadata !215), !dbg !284 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i227, i64 0, metadata !283, metadata !216), !dbg !284 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i028, i64 0, metadata !285, metadata !208), !dbg !286 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i129, i64 0, metadata !285, metadata !215), !dbg !286 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i230, i64 0, metadata !285, metadata !216), !dbg !286 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %65 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !287 ; line:116 col:33  ; CBufferLoadLegacy(handle,regIndex)
  %66 = extractvalue %dx.types.CBufRet.f32 %65, 3, !dbg !287 ; line:116 col:33
  %67 = fsub fast float 1.000000e+00, %66, !dbg !288 ; line:116 col:27
  %68 = fmul fast float %67, 2.560000e+02, !dbg !289 ; line:116 col:44
  %69 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !290 ; line:116 col:17
  call void @llvm.dbg.value(metadata float %68, i64 0, metadata !291, metadata !234), !dbg !290 ; var:"m" !DIExpression() func:"BlinnPhong"
  %.i031 = fadd fast float %.i019, %.i023, !dbg !293 ; line:117 col:38
  %.i132 = fadd fast float %.i120, %.i125, !dbg !293 ; line:117 col:38
  %.i233 = fadd fast float %.i221, %.i227, !dbg !293 ; line:117 col:38
  %70 = call float @dx.op.dot3.f32(i32 55, float %.i031, float %.i132, float %.i233, float %.i031, float %.i132, float %.i233), !dbg !294 ; line:117 col:22  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt6 = call float @dx.op.unary.f32(i32 25, float %70), !dbg !294 ; line:117 col:22  ; Rsqrt(value)
  %.i034 = fmul fast float %.i031, %Rsqrt6, !dbg !294 ; line:117 col:22
  %.i135 = fmul fast float %.i132, %Rsqrt6, !dbg !294 ; line:117 col:22
  %.i236 = fmul fast float %.i233, %Rsqrt6, !dbg !294 ; line:117 col:22
  %71 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !295 ; line:117 col:12
  call void @llvm.dbg.value(metadata float %.i034, i64 0, metadata !296, metadata !208), !dbg !295 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i135, i64 0, metadata !296, metadata !215), !dbg !295 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i236, i64 0, metadata !296, metadata !216), !dbg !295 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %72 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i034, float %.i135, float %.i236), !dbg !297 ; line:118 col:27  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate12 = call float @dx.op.unary.f32(i32 7, float %72), !dbg !298 ; line:118 col:18  ; Saturate(value)
  %73 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !299 ; line:118 col:11
  call void @llvm.dbg.value(metadata float %Saturate12, i64 0, metadata !300, metadata !234), !dbg !299 ; var:"cosH" !DIExpression() func:"BlinnPhong"
  %74 = fadd fast float %68, 8.000000e+00, !dbg !301 ; line:120 col:32
  %75 = fdiv fast float %74, 8.000000e+00, !dbg !302 ; line:120 col:40
  %Log14 = call float @dx.op.unary.f32(i32 23, float %Saturate12), !dbg !303 ; line:120 col:49  ; Log(value)
  %76 = fmul fast float %Log14, %68, !dbg !303 ; line:120 col:49
  %Exp15 = call float @dx.op.unary.f32(i32 21, float %76), !dbg !303 ; line:120 col:49  ; Exp(value)
  %77 = fmul fast float %75, %Exp15, !dbg !304 ; line:120 col:47
  %78 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !305 ; line:120 col:11
  call void @llvm.dbg.value(metadata float %77, i64 0, metadata !306, metadata !234), !dbg !305 ; var:"roughnessFactor" !DIExpression() func:"BlinnPhong"
  %79 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !307 ; line:121 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %80 = extractvalue %dx.types.CBufRet.f32 %79, 0, !dbg !307 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %80, i64 0, metadata !308, metadata !208), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  %81 = extractvalue %dx.types.CBufRet.f32 %79, 1, !dbg !307 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %81, i64 0, metadata !308, metadata !215), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  %82 = extractvalue %dx.types.CBufRet.f32 %79, 2, !dbg !307 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %82, i64 0, metadata !308, metadata !216), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %83 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !311 ; line:121 col:28
  call void @llvm.dbg.value(metadata float %.i023, i64 0, metadata !312, metadata !208), !dbg !313 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i125, i64 0, metadata !312, metadata !215), !dbg !313 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i227, i64 0, metadata !312, metadata !216), !dbg !313 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !314, metadata !208), !dbg !315 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !314, metadata !215), !dbg !315 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !314, metadata !216), !dbg !315 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %80, i64 0, metadata !308, metadata !208), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %81, i64 0, metadata !308, metadata !215), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %82, i64 0, metadata !308, metadata !216), !dbg !309 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %84 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i023, float %.i125, float %.i227), !dbg !316 ; line:79 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate11 = call float @dx.op.unary.f32(i32 7, float %84), !dbg !317 ; line:79 col:22  ; Saturate(value)
  %85 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !318 ; line:79 col:11
  call void @llvm.dbg.value(metadata float %Saturate11, i64 0, metadata !319, metadata !234), !dbg !318 ; var:"cosTheta" !DIExpression() func:"SchlickFresnel"
  %86 = fsub fast float 1.000000e+00, %Saturate11, !dbg !320 ; line:80 col:20
  %87 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !321 ; line:80 col:11
  call void @llvm.dbg.value(metadata float %86, i64 0, metadata !322, metadata !234), !dbg !321 ; var:"t" !DIExpression() func:"SchlickFresnel"
  %.i038 = fsub fast float 1.000000e+00, %80, !dbg !323 ; line:81 col:23
  %.i140 = fsub fast float 1.000000e+00, %81, !dbg !323 ; line:81 col:23
  %.i242 = fsub fast float 1.000000e+00, %82, !dbg !323 ; line:81 col:23
  %88 = fmul fast float %86, %86, !dbg !324 ; line:81 col:34
  %89 = fmul fast float %88, %86, !dbg !325 ; line:81 col:38
  %90 = fmul fast float %89, %86, !dbg !326 ; line:81 col:42
  %91 = fmul fast float %90, %86, !dbg !327 ; line:81 col:46
  %.i043 = fmul fast float %.i038, %91, !dbg !328 ; line:81 col:29
  %.i144 = fmul fast float %.i140, %91, !dbg !328 ; line:81 col:29
  %.i245 = fmul fast float %.i242, %91, !dbg !328 ; line:81 col:29
  %.i046 = fadd fast float %80, %.i043, !dbg !329 ; line:81 col:15
  %.i147 = fadd fast float %81, %.i144, !dbg !329 ; line:81 col:15
  %.i248 = fadd fast float %82, %.i245, !dbg !329 ; line:81 col:15
  %92 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !330 ; line:81 col:5
  %93 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !331 ; line:121 col:12
  call void @llvm.dbg.value(metadata float %.i046, i64 0, metadata !332, metadata !208), !dbg !331 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i147, i64 0, metadata !332, metadata !215), !dbg !331 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i248, i64 0, metadata !332, metadata !216), !dbg !331 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i049 = fmul fast float %77, %.i046, !dbg !333 ; line:122 col:45
  %.i150 = fmul fast float %77, %.i147, !dbg !333 ; line:122 col:45
  %.i251 = fmul fast float %77, %.i248, !dbg !333 ; line:122 col:45
  %94 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !334 ; line:122 col:12
  call void @llvm.dbg.value(metadata float %.i049, i64 0, metadata !335, metadata !208), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i150, i64 0, metadata !335, metadata !215), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i251, i64 0, metadata !335, metadata !216), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i053 = fadd fast float %.i049, 1.000000e+00, !dbg !336 ; line:123 col:55
  %.i155 = fadd fast float %.i150, 1.000000e+00, !dbg !336 ; line:123 col:55
  %.i257 = fadd fast float %.i251, 1.000000e+00, !dbg !336 ; line:123 col:55
  %.i058 = fdiv fast float %.i049, %.i053, !dbg !337 ; line:123 col:37
  %.i159 = fdiv fast float %.i150, %.i155, !dbg !337 ; line:123 col:37
  %.i260 = fdiv fast float %.i251, %.i257, !dbg !337 ; line:123 col:37
  %95 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !338 ; line:123 col:20
  call void @llvm.dbg.value(metadata float %.i058, i64 0, metadata !335, metadata !208), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i159, i64 0, metadata !335, metadata !215), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i260, i64 0, metadata !335, metadata !216), !dbg !334 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %96 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !339 ; line:125 col:25  ; CBufferLoadLegacy(handle,regIndex)
  %97 = extractvalue %dx.types.CBufRet.f32 %96, 0, !dbg !339 ; line:125 col:25
  %98 = extractvalue %dx.types.CBufRet.f32 %96, 1, !dbg !339 ; line:125 col:25
  %99 = extractvalue %dx.types.CBufRet.f32 %96, 2, !dbg !339 ; line:125 col:25
  %100 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !340 ; line:125 col:13
  %101 = getelementptr inbounds [3 x float], [3 x float]* %13, i32 0, i32 0, !dbg !340 ; line:125 col:13
  store float %97, float* %101, align 4, !dbg !340 ; line:125 col:13
  %102 = getelementptr inbounds [3 x float], [3 x float]* %13, i32 0, i32 1, !dbg !340 ; line:125 col:13
  store float %98, float* %102, align 4, !dbg !340 ; line:125 col:13
  %103 = getelementptr inbounds [3 x float], [3 x float]* %13, i32 0, i32 2, !dbg !340 ; line:125 col:13
  store float %99, float* %103, align 4, !dbg !340 ; line:125 col:13
  %104 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !341 ; line:87 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !343, metadata !234), !dbg !341 ; var:"i" !DIExpression() func:"ToonDiffuse"
  br label %.lr.ph2, !dbg !344 ; line:87 col:5

.lr.ph2:                                          ; preds = %41
  br label %105, !dbg !344 ; line:87 col:5

; <label>:105                                     ; preds = %123, %.lr.ph2
  %i.i.i.i.0 = phi i32 [ 0, %.lr.ph2 ], [ %124, %123 ]
  call void @llvm.dbg.value(metadata i32 %i.i.i.i.0, i64 0, metadata !343, metadata !234), !dbg !341 ; var:"i" !DIExpression() func:"ToonDiffuse"
  %106 = getelementptr [3 x float], [3 x float]* %13, i32 0, i32 %i.i.i.i.0, !dbg !345 ; line:89 col:13
  %107 = load float, float* %106, !dbg !345 ; line:89 col:13
  %108 = fcmp fast ole float %107, 0.000000e+00, !dbg !349 ; line:89 col:24
  br i1 %108, label %109, label %112, !dbg !350 ; line:89 col:13

; <label>:109                                     ; preds = %105
  %110 = getelementptr [3 x float], [3 x float]* %14, i32 0, i32 %i.i.i.i.0, !dbg !351 ; line:90 col:13
  %111 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !352 ; line:90 col:23
  store float 0x3FD99999A0000000, float* %110, !dbg !352 ; line:90 col:23
  br label %123, !dbg !351 ; line:90 col:13

; <label>:112                                     ; preds = %105
  %113 = getelementptr [3 x float], [3 x float]* %13, i32 0, i32 %i.i.i.i.0, !dbg !353 ; line:91 col:18
  %114 = load float, float* %113, !dbg !353 ; line:91 col:18
  %115 = fcmp fast ole float %114, 5.000000e-01, !dbg !355 ; line:91 col:29
  br i1 %115, label %116, label %119, !dbg !356 ; line:91 col:18

; <label>:116                                     ; preds = %112
  %117 = getelementptr [3 x float], [3 x float]* %14, i32 0, i32 %i.i.i.i.0, !dbg !357 ; line:92 col:13
  %118 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !358 ; line:92 col:23
  store float 0x3FE3333340000000, float* %117, !dbg !358 ; line:92 col:23
  br label %122, !dbg !357 ; line:92 col:13

; <label>:119                                     ; preds = %112
  %120 = getelementptr [3 x float], [3 x float]* %14, i32 0, i32 %i.i.i.i.0, !dbg !359 ; line:94 col:13
  %121 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !360 ; line:94 col:23
  store float 1.000000e+00, float* %120, !dbg !360 ; line:94 col:23
  br label %122, !dbg !340 ; line:125 col:13

; <label>:122                                     ; preds = %119, %116
  br label %123, !dbg !340 ; line:125 col:13

; <label>:123                                     ; preds = %122, %109
  %124 = add nsw i32 %i.i.i.i.0, 1, !dbg !361 ; line:87 col:29
  %125 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !361 ; line:87 col:29
  call void @llvm.dbg.value(metadata i32 %124, i64 0, metadata !343, metadata !234), !dbg !341 ; var:"i" !DIExpression() func:"ToonDiffuse"
  %126 = icmp slt i32 %124, 3, !dbg !362 ; line:87 col:23
  br i1 %126, label %105, label %".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i_crit_edge", !dbg !344 ; line:87 col:5

".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i_crit_edge": ; preds = %123
  br label %"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i", !dbg !344 ; line:87 col:5

"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i": ; preds = %".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i_crit_edge"
  %127 = getelementptr inbounds [3 x float], [3 x float]* %14, i32 0, i32 0, !dbg !363 ; line:96 col:12
  %128 = load float, float* %127, align 4, !dbg !363 ; line:96 col:12
  %129 = getelementptr inbounds [3 x float], [3 x float]* %14, i32 0, i32 1, !dbg !363 ; line:96 col:12
  %130 = load float, float* %129, align 4, !dbg !363 ; line:96 col:12
  %131 = getelementptr inbounds [3 x float], [3 x float]* %14, i32 0, i32 2, !dbg !363 ; line:96 col:12
  %132 = load float, float* %131, align 4, !dbg !363 ; line:96 col:12
  %133 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !364 ; line:96 col:5
  %134 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !365 ; line:125 col:50
  %135 = getelementptr inbounds [3 x float], [3 x float]* %11, i32 0, i32 0, !dbg !365 ; line:125 col:50
  store float %.i058, float* %135, align 4, !dbg !365 ; line:125 col:50
  %136 = getelementptr inbounds [3 x float], [3 x float]* %11, i32 0, i32 1, !dbg !365 ; line:125 col:50
  store float %.i159, float* %136, align 4, !dbg !365 ; line:125 col:50
  %137 = getelementptr inbounds [3 x float], [3 x float]* %11, i32 0, i32 2, !dbg !365 ; line:125 col:50
  store float %.i260, float* %137, align 4, !dbg !365 ; line:125 col:50
  %138 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !366 ; line:102 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !368, metadata !234), !dbg !366 ; var:"i" !DIExpression() func:"ToonSpecular"
  br label %.lr.ph3, !dbg !369 ; line:102 col:5

.lr.ph3:                                          ; preds = %"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i"
  br label %139, !dbg !369 ; line:102 col:5

; <label>:139                                     ; preds = %157, %.lr.ph3
  %i.i.2.i.i.0 = phi i32 [ 0, %.lr.ph3 ], [ %158, %157 ]
  call void @llvm.dbg.value(metadata i32 %i.i.2.i.i.0, i64 0, metadata !368, metadata !234), !dbg !366 ; var:"i" !DIExpression() func:"ToonSpecular"
  %140 = getelementptr [3 x float], [3 x float]* %11, i32 0, i32 %i.i.2.i.i.0, !dbg !370 ; line:104 col:13
  %141 = load float, float* %140, !dbg !370 ; line:104 col:13
  %142 = fcmp fast ole float %141, 0x3FB99999A0000000, !dbg !374 ; line:104 col:25
  br i1 %142, label %143, label %146, !dbg !375 ; line:104 col:13

; <label>:143                                     ; preds = %139
  %144 = getelementptr [3 x float], [3 x float]* %12, i32 0, i32 %i.i.2.i.i.0, !dbg !376 ; line:105 col:13
  %145 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !377 ; line:105 col:23
  store float 0.000000e+00, float* %144, !dbg !377 ; line:105 col:23
  br label %157, !dbg !376 ; line:105 col:13

; <label>:146                                     ; preds = %139
  %147 = getelementptr [3 x float], [3 x float]* %11, i32 0, i32 %i.i.2.i.i.0, !dbg !378 ; line:106 col:18
  %148 = load float, float* %147, !dbg !378 ; line:106 col:18
  %149 = fcmp fast ole float %148, 0x3FE99999A0000000, !dbg !380 ; line:106 col:30
  br i1 %149, label %150, label %153, !dbg !381 ; line:106 col:18

; <label>:150                                     ; preds = %146
  %151 = getelementptr [3 x float], [3 x float]* %12, i32 0, i32 %i.i.2.i.i.0, !dbg !382 ; line:107 col:13
  %152 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !383 ; line:107 col:23
  store float 5.000000e-01, float* %151, !dbg !383 ; line:107 col:23
  br label %156, !dbg !382 ; line:107 col:13

; <label>:153                                     ; preds = %146
  %154 = getelementptr [3 x float], [3 x float]* %12, i32 0, i32 %i.i.2.i.i.0, !dbg !384 ; line:109 col:13
  %155 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !385 ; line:109 col:23
  store float 0x3FE99999A0000000, float* %154, !dbg !385 ; line:109 col:23
  br label %156, !dbg !365 ; line:125 col:50

; <label>:156                                     ; preds = %153, %150
  br label %157, !dbg !365 ; line:125 col:50

; <label>:157                                     ; preds = %156, %143
  %158 = add nsw i32 %i.i.2.i.i.0, 1, !dbg !386 ; line:102 col:29
  %159 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !386 ; line:102 col:29
  call void @llvm.dbg.value(metadata i32 %158, i64 0, metadata !368, metadata !234), !dbg !366 ; var:"i" !DIExpression() func:"ToonSpecular"
  %160 = icmp slt i32 %158, 3, !dbg !387 ; line:102 col:23
  br i1 %160, label %139, label %".\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit_crit_edge", !dbg !369 ; line:102 col:5

".\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit_crit_edge": ; preds = %157
  br label %"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit", !dbg !369 ; line:102 col:5

"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit": ; preds = %".\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit_crit_edge"
  %161 = getelementptr inbounds [3 x float], [3 x float]* %12, i32 0, i32 0, !dbg !388 ; line:111 col:12
  %162 = load float, float* %161, align 4, !dbg !388 ; line:111 col:12
  %163 = getelementptr inbounds [3 x float], [3 x float]* %12, i32 0, i32 1, !dbg !388 ; line:111 col:12
  %164 = load float, float* %163, align 4, !dbg !388 ; line:111 col:12
  %165 = getelementptr inbounds [3 x float], [3 x float]* %12, i32 0, i32 2, !dbg !388 ; line:111 col:12
  %166 = load float, float* %165, align 4, !dbg !388 ; line:111 col:12
  %167 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !389 ; line:111 col:5
  %.i061 = fadd fast float %128, %162, !dbg !390 ; line:125 col:48
  %.i162 = fadd fast float %130, %164, !dbg !390 ; line:125 col:48
  %.i263 = fadd fast float %132, %166, !dbg !390 ; line:125 col:48
  %.i064 = fmul fast float %.i061, %.i028, !dbg !391 ; line:125 col:80
  %.i165 = fmul fast float %.i162, %.i129, !dbg !391 ; line:125 col:80
  %.i266 = fmul fast float %.i263, %.i230, !dbg !391 ; line:125 col:80
  %168 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !392 ; line:125 col:5
  %169 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !393 ; line:133 col:5
  %.i067 = fadd fast float %color.0.i0, %.i064, !dbg !394 ; line:173 col:19
  %.i168 = fadd fast float %color.0.i1, %.i165, !dbg !394 ; line:173 col:19
  %.i269 = fadd fast float %color.0.i2, %.i266, !dbg !394 ; line:173 col:19
  %170 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !394 ; line:173 col:19
  call void @llvm.dbg.value(metadata float %.i067, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i168, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i269, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %335, !dbg !395 ; line:174 col:13

; <label>:171                                     ; preds = %35
  %172 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !396 ; line:176 col:47
  %173 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !397 ; line:176 col:22
  %174 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !397 ; line:176 col:22
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !398, metadata !208), !dbg !399 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i120, i64 0, metadata !398, metadata !215), !dbg !399 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i221, i64 0, metadata !398, metadata !216), !dbg !399 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !400, metadata !208), !dbg !401 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !400, metadata !215), !dbg !401 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !400, metadata !216), !dbg !401 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !207, metadata !208), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !207, metadata !215), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !207, metadata !216), !dbg !209 ; var:"pos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %175 = mul i32 %i.0, 4, !dbg !402 ; line:138 col:29
  %176 = add i32 28, %175, !dbg !402 ; line:138 col:29
  %177 = add i32 %176, 3, !dbg !402 ; line:138 col:29
  %178 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %177), !dbg !402 ; line:138 col:29  ; CBufferLoadLegacy(handle,regIndex)
  %179 = extractvalue %dx.types.CBufRet.f32 %178, 0, !dbg !402 ; line:138 col:29
  %180 = extractvalue %dx.types.CBufRet.f32 %178, 1, !dbg !402 ; line:138 col:29
  %181 = extractvalue %dx.types.CBufRet.f32 %178, 2, !dbg !402 ; line:138 col:29
  %.i070 = fsub fast float %179, %4, !dbg !403 ; line:138 col:38
  %.i171 = fsub fast float %180, %5, !dbg !403 ; line:138 col:38
  %.i272 = fsub fast float %181, %6, !dbg !403 ; line:138 col:38
  %182 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !404 ; line:138 col:12
  call void @llvm.dbg.value(metadata float %.i070, i64 0, metadata !405, metadata !208), !dbg !404 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i171, i64 0, metadata !405, metadata !215), !dbg !404 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i272, i64 0, metadata !405, metadata !216), !dbg !404 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %183 = fmul fast float %.i070, %.i070, !dbg !406 ; line:139 col:22
  %184 = fmul fast float %.i171, %.i171, !dbg !406 ; line:139 col:22
  %185 = fadd fast float %183, %184, !dbg !406 ; line:139 col:22
  %186 = fmul fast float %.i272, %.i272, !dbg !406 ; line:139 col:22
  %187 = fadd fast float %185, %186, !dbg !406 ; line:139 col:22
  %Sqrt = call float @dx.op.unary.f32(i32 24, float %187), !dbg !406 ; line:139 col:22  ; Sqrt(value)
  %188 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !407 ; line:139 col:11
  call void @llvm.dbg.value(metadata float %Sqrt, i64 0, metadata !408, metadata !234), !dbg !407 ; var:"distance" !DIExpression() func:"ComputePointLight"
  %189 = mul i32 %i.0, 4, !dbg !409 ; line:141 col:26
  %190 = add i32 28, %189, !dbg !409 ; line:141 col:26
  %191 = add i32 %190, 2, !dbg !409 ; line:141 col:26
  %192 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %191), !dbg !409 ; line:141 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %193 = extractvalue %dx.types.CBufRet.f32 %192, 3, !dbg !409 ; line:141 col:26
  %194 = fcmp fast ogt float %Sqrt, %193, !dbg !411 ; line:141 col:18
  br i1 %194, label %195, label %196, !dbg !412 ; line:141 col:9

; <label>:195                                     ; preds = %171
  br label %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", !dbg !413 ; line:142 col:9

; <label>:196                                     ; preds = %171
  %197 = mul i32 %i.0, 4, !dbg !414 ; line:144 col:82
  %198 = add i32 28, %197, !dbg !414 ; line:144 col:82
  %199 = add i32 %198, 2, !dbg !414 ; line:144 col:82
  %200 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %199), !dbg !414 ; line:144 col:82  ; CBufferLoadLegacy(handle,regIndex)
  %201 = extractvalue %dx.types.CBufRet.f32 %200, 3, !dbg !414 ; line:144 col:82
  %202 = mul i32 %i.0, 4, !dbg !415 ; line:144 col:62
  %203 = add i32 28, %202, !dbg !415 ; line:144 col:62
  %204 = add i32 %203, 1, !dbg !415 ; line:144 col:62
  %205 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %204), !dbg !415 ; line:144 col:62  ; CBufferLoadLegacy(handle,regIndex)
  %206 = extractvalue %dx.types.CBufRet.f32 %205, 3, !dbg !415 ; line:144 col:62
  %207 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !416 ; line:144 col:25
  call void @llvm.dbg.value(metadata float %201, i64 0, metadata !417, metadata !234), !dbg !418 ; var:"falloffEnd" !DIExpression() func:"CalculateAttenuation"
  call void @llvm.dbg.value(metadata float %206, i64 0, metadata !420, metadata !234), !dbg !421 ; var:"falloffStart" !DIExpression() func:"CalculateAttenuation"
  call void @llvm.dbg.value(metadata float %Sqrt, i64 0, metadata !422, metadata !234), !dbg !423 ; var:"distance" !DIExpression() func:"CalculateAttenuation"
  %208 = fsub fast float %201, %Sqrt, !dbg !424 ; line:74 col:33
  %209 = fsub fast float %201, %206, !dbg !425 ; line:74 col:59
  %210 = fdiv fast float %208, %209, !dbg !426 ; line:74 col:45
  %Saturate10 = call float @dx.op.unary.f32(i32 7, float %210), !dbg !427 ; line:74 col:12  ; Saturate(value)
  %211 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !428 ; line:74 col:5
  %212 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !429 ; line:144 col:11
  call void @llvm.dbg.value(metadata float %Saturate10, i64 0, metadata !430, metadata !234), !dbg !429 ; var:"attenuation" !DIExpression() func:"ComputePointLight"
  %213 = call float @dx.op.dot3.f32(i32 55, float %.i070, float %.i171, float %.i272, float %.i070, float %.i171, float %.i272), !dbg !431 ; line:145 col:23  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt5 = call float @dx.op.unary.f32(i32 25, float %213), !dbg !431 ; line:145 col:23  ; Rsqrt(value)
  %.i073 = fmul fast float %.i070, %Rsqrt5, !dbg !431 ; line:145 col:23
  %.i174 = fmul fast float %.i171, %Rsqrt5, !dbg !431 ; line:145 col:23
  %.i275 = fmul fast float %.i272, %Rsqrt5, !dbg !431 ; line:145 col:23
  %214 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !432 ; line:145 col:12
  call void @llvm.dbg.value(metadata float %.i073, i64 0, metadata !433, metadata !208), !dbg !432 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i174, i64 0, metadata !433, metadata !215), !dbg !432 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i275, i64 0, metadata !433, metadata !216), !dbg !432 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %215 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i073, float %.i174, float %.i275), !dbg !434 ; line:146 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate9 = call float @dx.op.unary.f32(i32 7, float %215), !dbg !435 ; line:146 col:22  ; Saturate(value)
  %216 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !436 ; line:146 col:11
  call void @llvm.dbg.value(metadata float %Saturate9, i64 0, metadata !437, metadata !234), !dbg !436 ; var:"cosTheta" !DIExpression() func:"ComputePointLight"
  %217 = fmul fast float %Saturate9, %Saturate10, !dbg !438 ; line:147 col:37
  %218 = mul i32 %i.0, 4, !dbg !439 ; line:147 col:59
  %219 = add i32 28, %218, !dbg !439 ; line:147 col:59
  %220 = add i32 %219, 1, !dbg !439 ; line:147 col:59
  %221 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %220), !dbg !439 ; line:147 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %222 = extractvalue %dx.types.CBufRet.f32 %221, 0, !dbg !439 ; line:147 col:59
  %223 = extractvalue %dx.types.CBufRet.f32 %221, 1, !dbg !439 ; line:147 col:59
  %224 = extractvalue %dx.types.CBufRet.f32 %221, 2, !dbg !439 ; line:147 col:59
  %.i076 = fmul fast float %217, %222, !dbg !440 ; line:147 col:51
  %.i177 = fmul fast float %217, %223, !dbg !440 ; line:147 col:51
  %.i278 = fmul fast float %217, %224, !dbg !440 ; line:147 col:51
  %225 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !441 ; line:147 col:12
  call void @llvm.dbg.value(metadata float %.i076, i64 0, metadata !442, metadata !208), !dbg !441 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i177, i64 0, metadata !442, metadata !215), !dbg !441 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i278, i64 0, metadata !442, metadata !216), !dbg !441 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %226 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !443 ; line:148 col:12
  %227 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !443 ; line:148 col:12
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !279, metadata !208), !dbg !444 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i120, i64 0, metadata !279, metadata !215), !dbg !444 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i221, i64 0, metadata !279, metadata !216), !dbg !444 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !281, metadata !208), !dbg !445 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !281, metadata !215), !dbg !445 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !281, metadata !216), !dbg !445 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i073, i64 0, metadata !283, metadata !208), !dbg !446 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i174, i64 0, metadata !283, metadata !215), !dbg !446 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i275, i64 0, metadata !283, metadata !216), !dbg !446 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i076, i64 0, metadata !285, metadata !208), !dbg !447 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i177, i64 0, metadata !285, metadata !215), !dbg !447 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i278, i64 0, metadata !285, metadata !216), !dbg !447 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %228 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !448 ; line:116 col:33  ; CBufferLoadLegacy(handle,regIndex)
  %229 = extractvalue %dx.types.CBufRet.f32 %228, 3, !dbg !448 ; line:116 col:33
  %230 = fsub fast float 1.000000e+00, %229, !dbg !449 ; line:116 col:27
  %231 = fmul fast float %230, 2.560000e+02, !dbg !450 ; line:116 col:44
  %232 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !451 ; line:116 col:17
  call void @llvm.dbg.value(metadata float %231, i64 0, metadata !291, metadata !234), !dbg !451 ; var:"m" !DIExpression() func:"BlinnPhong"
  %.i079 = fadd fast float %.i019, %.i073, !dbg !452 ; line:117 col:38
  %.i180 = fadd fast float %.i120, %.i174, !dbg !452 ; line:117 col:38
  %.i281 = fadd fast float %.i221, %.i275, !dbg !452 ; line:117 col:38
  %233 = call float @dx.op.dot3.f32(i32 55, float %.i079, float %.i180, float %.i281, float %.i079, float %.i180, float %.i281), !dbg !453 ; line:117 col:22  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt = call float @dx.op.unary.f32(i32 25, float %233), !dbg !453 ; line:117 col:22  ; Rsqrt(value)
  %.i082 = fmul fast float %.i079, %Rsqrt, !dbg !453 ; line:117 col:22
  %.i183 = fmul fast float %.i180, %Rsqrt, !dbg !453 ; line:117 col:22
  %.i284 = fmul fast float %.i281, %Rsqrt, !dbg !453 ; line:117 col:22
  %234 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !454 ; line:117 col:12
  call void @llvm.dbg.value(metadata float %.i082, i64 0, metadata !296, metadata !208), !dbg !454 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i183, i64 0, metadata !296, metadata !215), !dbg !454 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i284, i64 0, metadata !296, metadata !216), !dbg !454 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %235 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i082, float %.i183, float %.i284), !dbg !455 ; line:118 col:27  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate8 = call float @dx.op.unary.f32(i32 7, float %235), !dbg !456 ; line:118 col:18  ; Saturate(value)
  %236 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !457 ; line:118 col:11
  call void @llvm.dbg.value(metadata float %Saturate8, i64 0, metadata !300, metadata !234), !dbg !457 ; var:"cosH" !DIExpression() func:"BlinnPhong"
  %237 = fadd fast float %231, 8.000000e+00, !dbg !458 ; line:120 col:32
  %238 = fdiv fast float %237, 8.000000e+00, !dbg !459 ; line:120 col:40
  %Log = call float @dx.op.unary.f32(i32 23, float %Saturate8), !dbg !460 ; line:120 col:49  ; Log(value)
  %239 = fmul fast float %Log, %231, !dbg !460 ; line:120 col:49
  %Exp = call float @dx.op.unary.f32(i32 21, float %239), !dbg !460 ; line:120 col:49  ; Exp(value)
  %240 = fmul fast float %238, %Exp, !dbg !461 ; line:120 col:47
  %241 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !462 ; line:120 col:11
  call void @llvm.dbg.value(metadata float %240, i64 0, metadata !306, metadata !234), !dbg !462 ; var:"roughnessFactor" !DIExpression() func:"BlinnPhong"
  %242 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !463 ; line:121 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %243 = extractvalue %dx.types.CBufRet.f32 %242, 0, !dbg !463 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %243, i64 0, metadata !308, metadata !208), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  %244 = extractvalue %dx.types.CBufRet.f32 %242, 1, !dbg !463 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %244, i64 0, metadata !308, metadata !215), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  %245 = extractvalue %dx.types.CBufRet.f32 %242, 2, !dbg !463 ; line:121 col:47
  call void @llvm.dbg.value(metadata float %245, i64 0, metadata !308, metadata !216), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %246 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !466 ; line:121 col:28
  call void @llvm.dbg.value(metadata float %.i073, i64 0, metadata !312, metadata !208), !dbg !467 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i174, i64 0, metadata !312, metadata !215), !dbg !467 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i275, i64 0, metadata !312, metadata !216), !dbg !467 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i016, i64 0, metadata !314, metadata !208), !dbg !468 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i117, i64 0, metadata !314, metadata !215), !dbg !468 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i218, i64 0, metadata !314, metadata !216), !dbg !468 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %243, i64 0, metadata !308, metadata !208), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %244, i64 0, metadata !308, metadata !215), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %245, i64 0, metadata !308, metadata !216), !dbg !464 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %247 = call float @dx.op.dot3.f32(i32 55, float %.i016, float %.i117, float %.i218, float %.i073, float %.i174, float %.i275), !dbg !469 ; line:79 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate = call float @dx.op.unary.f32(i32 7, float %247), !dbg !470 ; line:79 col:22  ; Saturate(value)
  %248 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !471 ; line:79 col:11
  call void @llvm.dbg.value(metadata float %Saturate, i64 0, metadata !319, metadata !234), !dbg !471 ; var:"cosTheta" !DIExpression() func:"SchlickFresnel"
  %249 = fsub fast float 1.000000e+00, %Saturate, !dbg !472 ; line:80 col:20
  %250 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !473 ; line:80 col:11
  call void @llvm.dbg.value(metadata float %249, i64 0, metadata !322, metadata !234), !dbg !473 ; var:"t" !DIExpression() func:"SchlickFresnel"
  %.i086 = fsub fast float 1.000000e+00, %243, !dbg !474 ; line:81 col:23
  %.i188 = fsub fast float 1.000000e+00, %244, !dbg !474 ; line:81 col:23
  %.i290 = fsub fast float 1.000000e+00, %245, !dbg !474 ; line:81 col:23
  %251 = fmul fast float %249, %249, !dbg !475 ; line:81 col:34
  %252 = fmul fast float %251, %249, !dbg !476 ; line:81 col:38
  %253 = fmul fast float %252, %249, !dbg !477 ; line:81 col:42
  %254 = fmul fast float %253, %249, !dbg !478 ; line:81 col:46
  %.i091 = fmul fast float %.i086, %254, !dbg !479 ; line:81 col:29
  %.i192 = fmul fast float %.i188, %254, !dbg !479 ; line:81 col:29
  %.i293 = fmul fast float %.i290, %254, !dbg !479 ; line:81 col:29
  %.i094 = fadd fast float %243, %.i091, !dbg !480 ; line:81 col:15
  %.i195 = fadd fast float %244, %.i192, !dbg !480 ; line:81 col:15
  %.i296 = fadd fast float %245, %.i293, !dbg !480 ; line:81 col:15
  %255 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !481 ; line:81 col:5
  %256 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !482 ; line:121 col:12
  call void @llvm.dbg.value(metadata float %.i094, i64 0, metadata !332, metadata !208), !dbg !482 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i195, i64 0, metadata !332, metadata !215), !dbg !482 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i296, i64 0, metadata !332, metadata !216), !dbg !482 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i097 = fmul fast float %240, %.i094, !dbg !483 ; line:122 col:45
  %.i198 = fmul fast float %240, %.i195, !dbg !483 ; line:122 col:45
  %.i299 = fmul fast float %240, %.i296, !dbg !483 ; line:122 col:45
  %257 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !484 ; line:122 col:12
  call void @llvm.dbg.value(metadata float %.i097, i64 0, metadata !335, metadata !208), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i198, i64 0, metadata !335, metadata !215), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i299, i64 0, metadata !335, metadata !216), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i0101 = fadd fast float %.i097, 1.000000e+00, !dbg !485 ; line:123 col:55
  %.i1103 = fadd fast float %.i198, 1.000000e+00, !dbg !485 ; line:123 col:55
  %.i2105 = fadd fast float %.i299, 1.000000e+00, !dbg !485 ; line:123 col:55
  %.i0106 = fdiv fast float %.i097, %.i0101, !dbg !486 ; line:123 col:37
  %.i1107 = fdiv fast float %.i198, %.i1103, !dbg !486 ; line:123 col:37
  %.i2108 = fdiv fast float %.i299, %.i2105, !dbg !486 ; line:123 col:37
  %258 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !487 ; line:123 col:20
  call void @llvm.dbg.value(metadata float %.i0106, i64 0, metadata !335, metadata !208), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i1107, i64 0, metadata !335, metadata !215), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i2108, i64 0, metadata !335, metadata !216), !dbg !484 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %259 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !488 ; line:125 col:25  ; CBufferLoadLegacy(handle,regIndex)
  %260 = extractvalue %dx.types.CBufRet.f32 %259, 0, !dbg !488 ; line:125 col:25
  %261 = extractvalue %dx.types.CBufRet.f32 %259, 1, !dbg !488 ; line:125 col:25
  %262 = extractvalue %dx.types.CBufRet.f32 %259, 2, !dbg !488 ; line:125 col:25
  %263 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !489 ; line:125 col:13
  %264 = getelementptr inbounds [3 x float], [3 x float]* %9, i32 0, i32 0, !dbg !489 ; line:125 col:13
  store float %260, float* %264, align 4, !dbg !489 ; line:125 col:13
  %265 = getelementptr inbounds [3 x float], [3 x float]* %9, i32 0, i32 1, !dbg !489 ; line:125 col:13
  store float %261, float* %265, align 4, !dbg !489 ; line:125 col:13
  %266 = getelementptr inbounds [3 x float], [3 x float]* %9, i32 0, i32 2, !dbg !489 ; line:125 col:13
  store float %262, float* %266, align 4, !dbg !489 ; line:125 col:13
  %267 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !490 ; line:87 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !343, metadata !234), !dbg !490 ; var:"i" !DIExpression() func:"ToonDiffuse"
  br label %.lr.ph, !dbg !491 ; line:87 col:5

.lr.ph:                                           ; preds = %196
  br label %268, !dbg !491 ; line:87 col:5

; <label>:268                                     ; preds = %286, %.lr.ph
  %i.i.i.i.4.0 = phi i32 [ 0, %.lr.ph ], [ %287, %286 ]
  call void @llvm.dbg.value(metadata i32 %i.i.i.i.4.0, i64 0, metadata !343, metadata !234), !dbg !490 ; var:"i" !DIExpression() func:"ToonDiffuse"
  %269 = getelementptr [3 x float], [3 x float]* %9, i32 0, i32 %i.i.i.i.4.0, !dbg !492 ; line:89 col:13
  %270 = load float, float* %269, !dbg !492 ; line:89 col:13
  %271 = fcmp fast ole float %270, 0.000000e+00, !dbg !493 ; line:89 col:24
  br i1 %271, label %272, label %275, !dbg !494 ; line:89 col:13

; <label>:272                                     ; preds = %268
  %273 = getelementptr [3 x float], [3 x float]* %10, i32 0, i32 %i.i.i.i.4.0, !dbg !495 ; line:90 col:13
  %274 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !496 ; line:90 col:23
  store float 0x3FD99999A0000000, float* %273, !dbg !496 ; line:90 col:23
  br label %286, !dbg !495 ; line:90 col:13

; <label>:275                                     ; preds = %268
  %276 = getelementptr [3 x float], [3 x float]* %9, i32 0, i32 %i.i.i.i.4.0, !dbg !497 ; line:91 col:18
  %277 = load float, float* %276, !dbg !497 ; line:91 col:18
  %278 = fcmp fast ole float %277, 5.000000e-01, !dbg !498 ; line:91 col:29
  br i1 %278, label %279, label %282, !dbg !499 ; line:91 col:18

; <label>:279                                     ; preds = %275
  %280 = getelementptr [3 x float], [3 x float]* %10, i32 0, i32 %i.i.i.i.4.0, !dbg !500 ; line:92 col:13
  %281 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !501 ; line:92 col:23
  store float 0x3FE3333340000000, float* %280, !dbg !501 ; line:92 col:23
  br label %285, !dbg !500 ; line:92 col:13

; <label>:282                                     ; preds = %275
  %283 = getelementptr [3 x float], [3 x float]* %10, i32 0, i32 %i.i.i.i.4.0, !dbg !502 ; line:94 col:13
  %284 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !503 ; line:94 col:23
  store float 1.000000e+00, float* %283, !dbg !503 ; line:94 col:23
  br label %285, !dbg !489 ; line:125 col:13

; <label>:285                                     ; preds = %282, %279
  br label %286, !dbg !489 ; line:125 col:13

; <label>:286                                     ; preds = %285, %272
  %287 = add nsw i32 %i.i.i.i.4.0, 1, !dbg !504 ; line:87 col:29
  %288 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !504 ; line:87 col:29
  call void @llvm.dbg.value(metadata i32 %287, i64 0, metadata !343, metadata !234), !dbg !490 ; var:"i" !DIExpression() func:"ToonDiffuse"
  %289 = icmp slt i32 %287, 3, !dbg !505 ; line:87 col:23
  br i1 %289, label %268, label %".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16_crit_edge", !dbg !491 ; line:87 col:5

".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16_crit_edge": ; preds = %286
  br label %"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16", !dbg !491 ; line:87 col:5

"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16": ; preds = %".\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16_crit_edge"
  %290 = getelementptr inbounds [3 x float], [3 x float]* %10, i32 0, i32 0, !dbg !506 ; line:96 col:12
  %291 = load float, float* %290, align 4, !dbg !506 ; line:96 col:12
  %292 = getelementptr inbounds [3 x float], [3 x float]* %10, i32 0, i32 1, !dbg !506 ; line:96 col:12
  %293 = load float, float* %292, align 4, !dbg !506 ; line:96 col:12
  %294 = getelementptr inbounds [3 x float], [3 x float]* %10, i32 0, i32 2, !dbg !506 ; line:96 col:12
  %295 = load float, float* %294, align 4, !dbg !506 ; line:96 col:12
  %296 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !507 ; line:96 col:5
  %297 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !508 ; line:125 col:50
  %298 = getelementptr inbounds [3 x float], [3 x float]* %7, i32 0, i32 0, !dbg !508 ; line:125 col:50
  store float %.i0106, float* %298, align 4, !dbg !508 ; line:125 col:50
  %299 = getelementptr inbounds [3 x float], [3 x float]* %7, i32 0, i32 1, !dbg !508 ; line:125 col:50
  store float %.i1107, float* %299, align 4, !dbg !508 ; line:125 col:50
  %300 = getelementptr inbounds [3 x float], [3 x float]* %7, i32 0, i32 2, !dbg !508 ; line:125 col:50
  store float %.i2108, float* %300, align 4, !dbg !508 ; line:125 col:50
  %301 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !509 ; line:102 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !368, metadata !234), !dbg !509 ; var:"i" !DIExpression() func:"ToonSpecular"
  br label %.lr.ph1, !dbg !510 ; line:102 col:5

.lr.ph1:                                          ; preds = %"\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z.exit.i.i.16"
  br label %302, !dbg !510 ; line:102 col:5

; <label>:302                                     ; preds = %320, %.lr.ph1
  %i.i.2.i.i.2.0 = phi i32 [ 0, %.lr.ph1 ], [ %321, %320 ]
  call void @llvm.dbg.value(metadata i32 %i.i.2.i.i.2.0, i64 0, metadata !368, metadata !234), !dbg !509 ; var:"i" !DIExpression() func:"ToonSpecular"
  %303 = getelementptr [3 x float], [3 x float]* %7, i32 0, i32 %i.i.2.i.i.2.0, !dbg !511 ; line:104 col:13
  %304 = load float, float* %303, !dbg !511 ; line:104 col:13
  %305 = fcmp fast ole float %304, 0x3FB99999A0000000, !dbg !512 ; line:104 col:25
  br i1 %305, label %306, label %309, !dbg !513 ; line:104 col:13

; <label>:306                                     ; preds = %302
  %307 = getelementptr [3 x float], [3 x float]* %8, i32 0, i32 %i.i.2.i.i.2.0, !dbg !514 ; line:105 col:13
  %308 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !515 ; line:105 col:23
  store float 0.000000e+00, float* %307, !dbg !515 ; line:105 col:23
  br label %320, !dbg !514 ; line:105 col:13

; <label>:309                                     ; preds = %302
  %310 = getelementptr [3 x float], [3 x float]* %7, i32 0, i32 %i.i.2.i.i.2.0, !dbg !516 ; line:106 col:18
  %311 = load float, float* %310, !dbg !516 ; line:106 col:18
  %312 = fcmp fast ole float %311, 0x3FE99999A0000000, !dbg !517 ; line:106 col:30
  br i1 %312, label %313, label %316, !dbg !518 ; line:106 col:18

; <label>:313                                     ; preds = %309
  %314 = getelementptr [3 x float], [3 x float]* %8, i32 0, i32 %i.i.2.i.i.2.0, !dbg !519 ; line:107 col:13
  %315 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !520 ; line:107 col:23
  store float 5.000000e-01, float* %314, !dbg !520 ; line:107 col:23
  br label %319, !dbg !519 ; line:107 col:13

; <label>:316                                     ; preds = %309
  %317 = getelementptr [3 x float], [3 x float]* %8, i32 0, i32 %i.i.2.i.i.2.0, !dbg !521 ; line:109 col:13
  %318 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !522 ; line:109 col:23
  store float 0x3FE99999A0000000, float* %317, !dbg !522 ; line:109 col:23
  br label %319, !dbg !508 ; line:125 col:50

; <label>:319                                     ; preds = %316, %313
  br label %320, !dbg !508 ; line:125 col:50

; <label>:320                                     ; preds = %319, %306
  %321 = add nsw i32 %i.i.2.i.i.2.0, 1, !dbg !523 ; line:102 col:29
  %322 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !523 ; line:102 col:29
  call void @llvm.dbg.value(metadata i32 %321, i64 0, metadata !368, metadata !234), !dbg !509 ; var:"i" !DIExpression() func:"ToonSpecular"
  %323 = icmp slt i32 %321, 3, !dbg !524 ; line:102 col:23
  br i1 %323, label %302, label %".\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i_crit_edge", !dbg !510 ; line:102 col:5

".\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i_crit_edge": ; preds = %320
  br label %"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i", !dbg !510 ; line:102 col:5

"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i": ; preds = %".\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i_crit_edge"
  %324 = getelementptr inbounds [3 x float], [3 x float]* %8, i32 0, i32 0, !dbg !525 ; line:111 col:12
  %325 = load float, float* %324, align 4, !dbg !525 ; line:111 col:12
  %326 = getelementptr inbounds [3 x float], [3 x float]* %8, i32 0, i32 1, !dbg !525 ; line:111 col:12
  %327 = load float, float* %326, align 4, !dbg !525 ; line:111 col:12
  %328 = getelementptr inbounds [3 x float], [3 x float]* %8, i32 0, i32 2, !dbg !525 ; line:111 col:12
  %329 = load float, float* %328, align 4, !dbg !525 ; line:111 col:12
  %330 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !526 ; line:111 col:5
  %.i0109 = fadd fast float %291, %325, !dbg !527 ; line:125 col:48
  %.i1110 = fadd fast float %293, %327, !dbg !527 ; line:125 col:48
  %.i2111 = fadd fast float %295, %329, !dbg !527 ; line:125 col:48
  %.i0112 = fmul fast float %.i0109, %.i076, !dbg !528 ; line:125 col:80
  %.i1113 = fmul fast float %.i1110, %.i177, !dbg !528 ; line:125 col:80
  %.i2114 = fmul fast float %.i2111, %.i278, !dbg !528 ; line:125 col:80
  %331 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !529 ; line:125 col:5
  br label %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", !dbg !530 ; line:148 col:5

"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit": ; preds = %"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i", %195
  %.0.i0 = phi float [ 0.000000e+00, %195 ], [ %.i0112, %"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i" ]
  %.0.i1 = phi float [ 0.000000e+00, %195 ], [ %.i1113, %"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i" ]
  %.0.i2 = phi float [ 0.000000e+00, %195 ], [ %.i2114, %"\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z.exit.i" ]
  %332 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !531 ; line:149 col:1
  %.i0115 = fadd fast float %color.0.i0, %.0.i0, !dbg !532 ; line:176 col:19
  %.i1116 = fadd fast float %color.0.i1, %.0.i1, !dbg !532 ; line:176 col:19
  %.i2117 = fadd fast float %color.0.i2, %.0.i2, !dbg !532 ; line:176 col:19
  %333 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !532 ; line:176 col:19
  call void @llvm.dbg.value(metadata float %.i0115, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i1116, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i2117, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %335, !dbg !533 ; line:177 col:13

; <label>:334                                     ; preds = %35
  br label %335, !dbg !534 ; line:179 col:13

; <label>:335                                     ; preds = %334, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", %"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit"
  %color.1.i0 = phi float [ %color.0.i0, %334 ], [ %.i0115, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i067, %"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit" ]
  %color.1.i1 = phi float [ %color.0.i1, %334 ], [ %.i1116, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i168, %"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit" ]
  %color.1.i2 = phi float [ %color.0.i2, %334 ], [ %.i2117, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i269, %"\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z.exit" ]
  call void @llvm.dbg.value(metadata float %color.1.i0, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.1.i1, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.1.i2, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %336, !dbg !535 ; line:181 col:5

; <label>:336                                     ; preds = %335
  %337 = add nsw i32 %i.0, 1, !dbg !536 ; line:167 col:53
  %338 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !536 ; line:167 col:53
  call void @llvm.dbg.value(metadata i32 %337, i64 0, metadata !233, metadata !234), !dbg !232 ; var:"i" !DIExpression() func:"PS"
  %339 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 92), !dbg !254 ; line:167 col:41  ; CBufferLoadLegacy(handle,regIndex)
  %340 = extractvalue %dx.types.CBufRet.i32 %339, 0, !dbg !254 ; line:167 col:41
  %341 = icmp slt i32 %337, %340, !dbg !255 ; line:167 col:23
  %342 = icmp ne i1 %341, false, !dbg !255 ; line:167 col:23
  %343 = icmp ne i1 %342, false, !dbg !256 ; line:167 col:5
  br i1 %343, label %35, label %._crit_edge, !dbg !256 ; line:167 col:5

._crit_edge:                                      ; preds = %336
  br label %344, !dbg !256 ; line:167 col:5

; <label>:344                                     ; preds = %._crit_edge, %0
  %color.2.i0 = phi float [ %color.1.i0, %._crit_edge ], [ %.i0, %0 ]
  %color.2.i1 = phi float [ %color.1.i1, %._crit_edge ], [ %.i1, %0 ]
  %color.2.i2 = phi float [ %color.1.i2, %._crit_edge ], [ %.i2, %0 ]
  call void @llvm.dbg.value(metadata float %color.2.i0, i64 0, metadata !224, metadata !208), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.2.i1, i64 0, metadata !224, metadata !215), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.2.i2, i64 0, metadata !224, metadata !216), !dbg !223 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %345 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !537 ; line:182 col:5
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %color.2.i0), !dbg !537 ; line:182 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %color.2.i1), !dbg !537 ; line:182 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %color.2.i2), !dbg !537 ; line:182 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float 1.000000e+00), !dbg !537 ; line:182 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  ret void, !dbg !537 ; line:182 col:5
}

; Function Attrs: nounwind readnone
declare void @llvm.dbg.value(metadata, i64, metadata, metadata) #0

; Function Attrs: nounwind readnone
declare float @dx.op.loadInput.f32(i32, i32, i32, i8, i32) #0

; Function Attrs: nounwind
declare void @dx.op.storeOutput.f32(i32, i32, i32, i8, float) #1

; Function Attrs: nounwind readnone
declare float @dx.op.dot3.f32(i32, float, float, float, float, float, float) #0

; Function Attrs: nounwind readnone
declare float @dx.op.unary.f32(i32, float) #0

; Function Attrs: nounwind readonly
declare %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32, %dx.types.Handle, i32) #2

; Function Attrs: nounwind readonly
declare %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32, %dx.types.Handle, i32) #2

; Function Attrs: nounwind readonly
declare %dx.types.Handle @dx.op.createHandle(i32, i8, i32, i32, i1) #2

attributes #0 = { nounwind readnone }
attributes #1 = { nounwind }
attributes #2 = { nounwind readonly }

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!134, !135}
!llvm.ident = !{!136}
!dx.source.contents = !{!137}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!138}
!dx.source.args = !{!139}
!dx.version = !{!140}
!dx.valver = !{!141}
!dx.shaderModel = !{!142}
!dx.resources = !{!143}
!dx.typeAnnotations = !{!147, !183}
!dx.viewIdState = !{!186}
!dx.entryPoints = !{!187}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !16, globals: !75)
!1 = !DIFile(filename: "Assets\5CShaders\5CBasic.hlsl", directory: "")
!2 = !{}
!3 = !{!4}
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
!16 = !{!17, !41, !59, !62, !65, !68, !69, !72}
!17 = !DISubprogram(name: "PS", scope: !1, file: !1, line: 162, type: !18, isLocal: false, isDefinition: true, scopeLine: 163, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @PS)
!18 = !DISubroutineType(types: !19)
!19 = !{!4, !20}
!20 = !DICompositeType(tag: DW_TAG_structure_type, name: "VertexOut", file: !1, line: 60, size: 384, align: 32, elements: !21)
!21 = !{!22, !23, !32, !33}
!22 = !DIDerivedType(tag: DW_TAG_member, name: "posH", scope: !20, file: !1, line: 62, baseType: !4, size: 128, align: 32)
!23 = !DIDerivedType(tag: DW_TAG_member, name: "posWorld", scope: !20, file: !1, line: 63, baseType: !24, size: 96, align: 32, offset: 128)
!24 = !DIDerivedType(tag: DW_TAG_typedef, name: "float3", file: !1, baseType: !25)
!25 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 3>", file: !1, size: 96, align: 32, elements: !26, templateParams: !30)
!26 = !{!27, !28, !29}
!27 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !25, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!28 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !25, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!29 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !25, file: !1, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!30 = !{!13, !31}
!31 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 3)
!32 = !DIDerivedType(tag: DW_TAG_member, name: "normal", scope: !20, file: !1, line: 64, baseType: !24, size: 96, align: 32, offset: 224)
!33 = !DIDerivedType(tag: DW_TAG_member, name: "uv", scope: !20, file: !1, line: 65, baseType: !34, size: 64, align: 32, offset: 320)
!34 = !DIDerivedType(tag: DW_TAG_typedef, name: "float2", file: !1, baseType: !35)
!35 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 2>", file: !1, size: 64, align: 32, elements: !36, templateParams: !39)
!36 = !{!37, !38}
!37 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !35, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!38 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !35, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!39 = !{!13, !40}
!40 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 2)
!41 = !DISubprogram(name: "ComputeDirectionalLight", linkageName: "\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z", scope: !1, file: !1, line: 128, type: !42, isLocal: false, isDefinition: true, scopeLine: 129, flags: DIFlagPrototyped, isOptimized: false)
!42 = !DISubroutineType(types: !43)
!43 = !{!24, !44, !54, !24, !24}
!44 = !DICompositeType(tag: DW_TAG_structure_type, name: "Light", file: !1, line: 8, size: 512, align: 32, elements: !45)
!45 = !{!46, !47, !48, !49, !50, !51, !52, !53}
!46 = !DIDerivedType(tag: DW_TAG_member, name: "type", scope: !44, file: !1, line: 10, baseType: !15, size: 32, align: 32)
!47 = !DIDerivedType(tag: DW_TAG_member, name: "pad", scope: !44, file: !1, line: 11, baseType: !24, size: 96, align: 32, offset: 32)
!48 = !DIDerivedType(tag: DW_TAG_member, name: "strength", scope: !44, file: !1, line: 12, baseType: !24, size: 96, align: 32, offset: 128)
!49 = !DIDerivedType(tag: DW_TAG_member, name: "falloffStart", scope: !44, file: !1, line: 13, baseType: !8, size: 32, align: 32, offset: 224)
!50 = !DIDerivedType(tag: DW_TAG_member, name: "direction", scope: !44, file: !1, line: 14, baseType: !24, size: 96, align: 32, offset: 256)
!51 = !DIDerivedType(tag: DW_TAG_member, name: "falloffEnd", scope: !44, file: !1, line: 15, baseType: !8, size: 32, align: 32, offset: 352)
!52 = !DIDerivedType(tag: DW_TAG_member, name: "position", scope: !44, file: !1, line: 16, baseType: !24, size: 96, align: 32, offset: 384)
!53 = !DIDerivedType(tag: DW_TAG_member, name: "spotlightPower", scope: !44, file: !1, line: 17, baseType: !8, size: 32, align: 32, offset: 480)
!54 = !DICompositeType(tag: DW_TAG_structure_type, name: "Material", file: !1, line: 25, size: 256, align: 32, elements: !55)
!55 = !{!56, !57, !58}
!56 = !DIDerivedType(tag: DW_TAG_member, name: "diffuseAlbedo", scope: !54, file: !1, line: 27, baseType: !4, size: 128, align: 32)
!57 = !DIDerivedType(tag: DW_TAG_member, name: "fresnelR0", scope: !54, file: !1, line: 28, baseType: !24, size: 96, align: 32, offset: 128)
!58 = !DIDerivedType(tag: DW_TAG_member, name: "roughness", scope: !54, file: !1, line: 29, baseType: !8, size: 32, align: 32, offset: 224)
!59 = !DISubprogram(name: "BlinnPhong", linkageName: "\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z", scope: !1, file: !1, line: 114, type: !60, isLocal: false, isDefinition: true, scopeLine: 115, flags: DIFlagPrototyped, isOptimized: false)
!60 = !DISubroutineType(types: !61)
!61 = !{!24, !24, !24, !24, !24, !54}
!62 = !DISubprogram(name: "SchlickFresnel", linkageName: "\01?SchlickFresnel@@YA?AV?$vector@M$02@@V1@00@Z", scope: !1, file: !1, line: 77, type: !63, isLocal: false, isDefinition: true, scopeLine: 78, flags: DIFlagPrototyped, isOptimized: false)
!63 = !DISubroutineType(types: !64)
!64 = !{!24, !24, !24, !24}
!65 = !DISubprogram(name: "ToonDiffuse", linkageName: "\01?ToonDiffuse@@YA?AV?$vector@M$02@@V1@@Z", scope: !1, file: !1, line: 84, type: !66, isLocal: false, isDefinition: true, scopeLine: 85, flags: DIFlagPrototyped, isOptimized: false)
!66 = !DISubroutineType(types: !67)
!67 = !{!24, !24}
!68 = !DISubprogram(name: "ToonSpecular", linkageName: "\01?ToonSpecular@@YA?AV?$vector@M$02@@V1@@Z", scope: !1, file: !1, line: 99, type: !66, isLocal: false, isDefinition: true, scopeLine: 100, flags: DIFlagPrototyped, isOptimized: false)
!69 = !DISubprogram(name: "ComputePointLight", linkageName: "\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z", scope: !1, file: !1, line: 136, type: !70, isLocal: false, isDefinition: true, scopeLine: 137, flags: DIFlagPrototyped, isOptimized: false)
!70 = !DISubroutineType(types: !71)
!71 = !{!24, !44, !54, !24, !24, !24}
!72 = !DISubprogram(name: "CalculateAttenuation", linkageName: "\01?CalculateAttenuation@@YAMMMM@Z", scope: !1, file: !1, line: 72, type: !73, isLocal: false, isDefinition: true, scopeLine: 73, flags: DIFlagPrototyped, isOptimized: false)
!73 = !DISubroutineType(types: !74)
!74 = !{!8, !8, !8, !8}
!75 = !{!76, !105, !109}
!76 = !DIGlobalVariable(name: "gObjectConstants", linkageName: "\01?gObjectConstants@@3U?$ConstantBuffer@UObjectConstants@@@@A", scope: !0, file: !1, line: 68, type: !77, isLocal: false, isDefinition: true)
!77 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<ObjectConstants>", file: !1, line: 68, size: 32, align: 32, elements: !2, templateParams: !78)
!78 = !{!79}
!79 = !DITemplateTypeParameter(name: "T", type: !80)
!80 = !DICompositeType(tag: DW_TAG_structure_type, name: "ObjectConstants", file: !1, line: 20, size: 512, align: 32, elements: !81)
!81 = !{!82}
!82 = !DIDerivedType(tag: DW_TAG_member, name: "world", scope: !80, file: !1, line: 22, baseType: !83, size: 512, align: 32)
!83 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 68, baseType: !84)
!84 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 68, size: 512, align: 32, elements: !85, templateParams: !102)
!85 = !{!86, !87, !88, !89, !90, !91, !92, !93, !94, !95, !96, !97, !98, !99, !100, !101}
!86 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!87 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!88 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!89 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!90 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!91 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!92 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!93 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!94 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!95 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!96 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!97 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!98 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!99 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!100 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!101 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !84, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!102 = !{!13, !103, !104}
!103 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!104 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!105 = !DIGlobalVariable(name: "gMaterial", linkageName: "\01?gMaterial@@3U?$ConstantBuffer@UMaterial@@@@A", scope: !0, file: !1, line: 69, type: !106, isLocal: false, isDefinition: true)
!106 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<Material>", file: !1, line: 69, size: 32, align: 32, elements: !2, templateParams: !107)
!107 = !{!108}
!108 = !DITemplateTypeParameter(name: "T", type: !54)
!109 = !DIGlobalVariable(name: "gFrameConstants", linkageName: "\01?gFrameConstants@@3U?$ConstantBuffer@UFrameConstants@@@@A", scope: !0, file: !1, line: 70, type: !110, isLocal: false, isDefinition: true)
!110 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<FrameConstants>", file: !1, line: 70, size: 32, align: 32, elements: !2, templateParams: !111)
!111 = !{!112}
!112 = !DITemplateTypeParameter(name: "T", type: !113)
!113 = !DICompositeType(tag: DW_TAG_structure_type, name: "FrameConstants", file: !1, line: 32, size: 11808, align: 32, elements: !114)
!114 = !{!115, !116, !117, !118, !119, !120, !121, !122, !123, !124, !125, !126, !127, !128, !129, !133}
!115 = !DIDerivedType(tag: DW_TAG_member, name: "view", scope: !113, file: !1, line: 34, baseType: !83, size: 512, align: 32)
!116 = !DIDerivedType(tag: DW_TAG_member, name: "invView", scope: !113, file: !1, line: 35, baseType: !83, size: 512, align: 32, offset: 512)
!117 = !DIDerivedType(tag: DW_TAG_member, name: "proj", scope: !113, file: !1, line: 36, baseType: !83, size: 512, align: 32, offset: 1024)
!118 = !DIDerivedType(tag: DW_TAG_member, name: "invProj", scope: !113, file: !1, line: 37, baseType: !83, size: 512, align: 32, offset: 1536)
!119 = !DIDerivedType(tag: DW_TAG_member, name: "viewProj", scope: !113, file: !1, line: 38, baseType: !83, size: 512, align: 32, offset: 2048)
!120 = !DIDerivedType(tag: DW_TAG_member, name: "invViewProj", scope: !113, file: !1, line: 39, baseType: !83, size: 512, align: 32, offset: 2560)
!121 = !DIDerivedType(tag: DW_TAG_member, name: "viewPos", scope: !113, file: !1, line: 40, baseType: !4, size: 128, align: 32, offset: 3072)
!122 = !DIDerivedType(tag: DW_TAG_member, name: "renderTargetSize", scope: !113, file: !1, line: 41, baseType: !34, size: 64, align: 32, offset: 3200)
!123 = !DIDerivedType(tag: DW_TAG_member, name: "invRenderTargetSize", scope: !113, file: !1, line: 42, baseType: !34, size: 64, align: 32, offset: 3264)
!124 = !DIDerivedType(tag: DW_TAG_member, name: "nearZ", scope: !113, file: !1, line: 43, baseType: !8, size: 32, align: 32, offset: 3328)
!125 = !DIDerivedType(tag: DW_TAG_member, name: "farZ", scope: !113, file: !1, line: 44, baseType: !8, size: 32, align: 32, offset: 3360)
!126 = !DIDerivedType(tag: DW_TAG_member, name: "totalTime", scope: !113, file: !1, line: 45, baseType: !8, size: 32, align: 32, offset: 3392)
!127 = !DIDerivedType(tag: DW_TAG_member, name: "deltaTime", scope: !113, file: !1, line: 46, baseType: !8, size: 32, align: 32, offset: 3424)
!128 = !DIDerivedType(tag: DW_TAG_member, name: "ambientLight", scope: !113, file: !1, line: 47, baseType: !4, size: 128, align: 32, offset: 3456)
!129 = !DIDerivedType(tag: DW_TAG_member, name: "lights", scope: !113, file: !1, line: 48, baseType: !130, size: 8192, align: 32, offset: 3584)
!130 = !DICompositeType(tag: DW_TAG_array_type, baseType: !44, size: 8192, align: 32, elements: !131)
!131 = !{!132}
!132 = !DISubrange(count: 16)
!133 = !DIDerivedType(tag: DW_TAG_member, name: "numLights", scope: !113, file: !1, line: 49, baseType: !15, size: 32, align: 32, offset: 11776)
!134 = !{i32 2, !"Dwarf Version", i32 4}
!135 = !{i32 2, !"Debug Info Version", i32 3}
!136 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!137 = !{!"Assets\5CShaders\5CBasic.hlsl", !"#pragma pack_matrix(row_major)\0D\0A\0D\0A#define MAX_LIGHTS 16\0D\0A\0D\0A#define LIGHT_TYPE_DIRECTIONAL 0\0D\0A#define LIGHT_TYPE_POINT 1\0D\0A\0D\0Astruct Light\0D\0A{\0D\0A    int type;\0D\0A    float3 pad;\0D\0A    float3 strength;\0D\0A    float falloffStart;\0D\0A    float3 direction;\0D\0A    float falloffEnd;\0D\0A    float3 position;\0D\0A    float spotlightPower;\0D\0A};\0D\0A\0D\0Astruct ObjectConstants\0D\0A{\0D\0A    float4x4 world;\0D\0A};\0D\0A\0D\0Astruct Material\0D\0A{\0D\0A    float4 diffuseAlbedo;\0D\0A    float3 fresnelR0;\0D\0A    float roughness;\0D\0A};\0D\0A\0D\0Astruct FrameConstants\0D\0A{\0D\0A    float4x4 view;\0D\0A    float4x4 invView;\0D\0A    float4x4 proj;\0D\0A    float4x4 invProj;\0D\0A    float4x4 viewProj;\0D\0A    float4x4 invViewProj;\0D\0A    float4 viewPos;\0D\0A    float2 renderTargetSize;\0D\0A    float2 invRenderTargetSize;\0D\0A    float nearZ;\0D\0A    float farZ;\0D\0A    float totalTime;\0D\0A    float deltaTime;\0D\0A    float4 ambientLight;\0D\0A    Light lights[MAX_LIGHTS];\0D\0A    int numLights;\0D\0A};\0D\0A\0D\0A\0D\0Astruct VertexIn\0D\0A{\0D\0A    float3 pos : POSITION;\0D\0A    float3 normal : NORMAL;\0D\0A    float2 uv : UV;\0D\0A};\0D\0A\0D\0Astruct VertexOut\0D\0A{\0D\0A    float4 posH : SV_POSITION;\0D\0A    float3 posWorld : TEXCOORD0;\0D\0A    float3 normal : TEXCOORD1;\0D\0A    float2 uv : TEXCOORD2;\0D\0A};\0D\0A\0D\0AConstantBuffer<ObjectConstants> gObjectConstants : register(b0);\0D\0AConstantBuffer<Material> gMaterial : register(b1);\0D\0AConstantBuffer<FrameConstants> gFrameConstants : register(b2);\0D\0A\0D\0Afloat CalculateAttenuation(float distance, float falloffStart, float falloffEnd)\0D\0A{\0D\0A    return saturate((falloffEnd - distance) / (falloffEnd - falloffStart));\0D\0A}\0D\0A\0D\0Afloat3 SchlickFresnel(float3 r0, float3 normal, float3 lightDir)\0D\0A{\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float t = 1.0f - cosTheta;\0D\0A    return r0 + (1.0f - r0) * (t * t * t * t * t);\0D\0A}\0D\0A\0D\0Afloat3 ToonDiffuse(float3 diffuse)\0D\0A{\0D\0A    float3 result;\0D\0A    for (int i = 0; i < 3; i++)\0D\0A    {\0D\0A        if (diffuse[i] <= 0.0f)\0D\0A            result[i] = 0.4f;\0D\0A        else if (diffuse[i] <= 0.5)\0D\0A            result[i] = 0.6f;\0D\0A        else\0D\0A            result[i] = 1.0f;\0D\0A    }\0D\0A    return result;\0D\0A}\0D\0A\0D\0Afloat3 ToonSpecular(float3 specular)\0D\0A{\0D\0A    float3 result;\0D\0A    for (int i = 0; i < 3; i++)\0D\0A    {\0D\0A        if (specular[i] <= 0.1f)\0D\0A            result[i] = 0.0f;\0D\0A        else if (specular[i] <= 0.8f)\0D\0A            result[i] = 0.5f;\0D\0A        else\0D\0A            result[i] = 0.8f;\0D\0A    }\0D\0A    return result;\0D\0A}\0D\0A\0D\0Afloat3 BlinnPhong(float3 lightStrength, float3 lightDir, float3 normal, float3 toEye, Material mat)\0D\0A{\0D\0A    const float m = (1.0f - mat.roughness) * 256.0f;\0D\0A    float3 halfVec = normalize(toEye + lightDir);\0D\0A    float cosH = saturate(dot(normal, halfVec));\0D\0A\0D\0A    float roughnessFactor = (m + 8.0f) / 8.0f * pow(cosH, m);\0D\0A    float3 fresnelFactor = SchlickFresnel(mat.fresnelR0, normal, lightDir);\0D\0A    float3 specularAlbedo = roughnessFactor * fresnelFactor;\0D\0A    specularAlbedo = specularAlbedo / (specularAlbedo + 1.0f);\0D\0A\0D\0A    return (ToonDiffuse(mat.diffuseAlbedo.rgb) + ToonSpecular(specularAlbedo)) * lightStrength;\0D\0A}\0D\0A\0D\0Afloat3 ComputeDirectionalLight(Light light, Material material, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightDir = -light.direction;\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0Afloat3 ComputePointLight(Light light, Material material, float3 pos, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightVec = light.position - pos;\0D\0A    float distance = length(lightVec);\0D\0A\0D\0A    if (distance > light.falloffEnd)\0D\0A        return 0.0f;\0D\0A\0D\0A    float attenuation = CalculateAttenuation(distance, light.falloffStart, light.falloffEnd);\0D\0A    float3 lightDir = normalize(lightVec);\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * attenuation * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0AVertexOut VS(VertexIn vin)\0D\0A{\0D\0A    VertexOut vout;\0D\0A    float4 posWorld = mul(float4(vin.pos, 1.0f), gObjectConstants.world);\0D\0A    vout.posH = mul(posWorld, gFrameConstants.viewProj);\0D\0A    vout.posWorld = posWorld.xyz;\0D\0A    vout.normal = mul(vin.normal, (float3x3) gObjectConstants.world);\0D\0A    vout.uv = vin.uv;\0D\0A    return vout;\0D\0A}\0D\0A\0D\0Afloat4 PS(VertexOut vout) : SV_TARGET\0D\0A{\0D\0A    float3 color = gFrameConstants.ambientLight.xyz * gMaterial.diffuseAlbedo.xyz;\0D\0A    float3 normal = normalize(vout.normal);\0D\0A    float3 toEye = gFrameConstants.viewPos.xyz - vout.posWorld;\0D\0A    for (int i = 0; i < gFrameConstants.numLights; i++)\0D\0A    {\0D\0A        Light light = gFrameConstants.lights[i];\0D\0A        switch (gFrameConstants.lights[i].type) \0D\0A        {\0D\0A        case LIGHT_TYPE_DIRECTIONAL:\0D\0A            color += ComputeDirectionalLight(light, gMaterial, normal, toEye);\0D\0A            break;\0D\0A        case LIGHT_TYPE_POINT:\0D\0A            color += ComputePointLight(light, gMaterial, vout.posWorld, normal, toEye);\0D\0A            break;\0D\0A        default:\0D\0A            break;\0D\0A        }\0D\0A    }\0D\0A    return float4(color, 1.0f);\0D\0A    //  return float4(0.0f, vout.uv.y, 0.0f, 1.0f);\0D\0A}\0D\0A"}
!138 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!139 = !{!"-E", !"PS", !"-T", !"ps_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_ps.cso", !"-Qembed_debug"}
!140 = !{i32 1, i32 0}
!141 = !{i32 1, i32 8}
!142 = !{!"ps", i32 6, i32 0}
!143 = !{null, null, !144, null}
!144 = !{!145, !146}
!145 = !{i32 0, %gMaterial* undef, !"gMaterial", i32 0, i32 1, i32 1, i32 32, null}
!146 = !{i32 1, %hostlayout.gFrameConstants* undef, !"gFrameConstants", i32 0, i32 2, i32 1, i32 1476, null}
!147 = !{i32 0, %struct.Material undef, !148, %struct.Light undef, !152, %gMaterial undef, !161, %hostlayout.struct.FrameConstants undef, !163, %hostlayout.gFrameConstants undef, !181}
!148 = !{i32 32, !149, !150, !151}
!149 = !{i32 6, !"diffuseAlbedo", i32 3, i32 0, i32 7, i32 9}
!150 = !{i32 6, !"fresnelR0", i32 3, i32 16, i32 7, i32 9}
!151 = !{i32 6, !"roughness", i32 3, i32 28, i32 7, i32 9}
!152 = !{i32 64, !153, !154, !155, !156, !157, !158, !159, !160}
!153 = !{i32 6, !"type", i32 3, i32 0, i32 7, i32 4}
!154 = !{i32 6, !"pad", i32 3, i32 4, i32 7, i32 9}
!155 = !{i32 6, !"strength", i32 3, i32 16, i32 7, i32 9}
!156 = !{i32 6, !"falloffStart", i32 3, i32 28, i32 7, i32 9}
!157 = !{i32 6, !"direction", i32 3, i32 32, i32 7, i32 9}
!158 = !{i32 6, !"falloffEnd", i32 3, i32 44, i32 7, i32 9}
!159 = !{i32 6, !"position", i32 3, i32 48, i32 7, i32 9}
!160 = !{i32 6, !"spotlightPower", i32 3, i32 60, i32 7, i32 9}
!161 = !{i32 32, !162}
!162 = !{i32 6, !"gMaterial", i32 3, i32 0}
!163 = !{i32 1476, !164, !166, !167, !168, !169, !170, !171, !172, !173, !174, !175, !176, !177, !178, !179, !180}
!164 = !{i32 6, !"view", i32 2, !165, i32 3, i32 0, i32 7, i32 9}
!165 = !{i32 4, i32 4, i32 1}
!166 = !{i32 6, !"invView", i32 2, !165, i32 3, i32 64, i32 7, i32 9}
!167 = !{i32 6, !"proj", i32 2, !165, i32 3, i32 128, i32 7, i32 9}
!168 = !{i32 6, !"invProj", i32 2, !165, i32 3, i32 192, i32 7, i32 9}
!169 = !{i32 6, !"viewProj", i32 2, !165, i32 3, i32 256, i32 7, i32 9}
!170 = !{i32 6, !"invViewProj", i32 2, !165, i32 3, i32 320, i32 7, i32 9}
!171 = !{i32 6, !"viewPos", i32 3, i32 384, i32 7, i32 9}
!172 = !{i32 6, !"renderTargetSize", i32 3, i32 400, i32 7, i32 9}
!173 = !{i32 6, !"invRenderTargetSize", i32 3, i32 408, i32 7, i32 9}
!174 = !{i32 6, !"nearZ", i32 3, i32 416, i32 7, i32 9}
!175 = !{i32 6, !"farZ", i32 3, i32 420, i32 7, i32 9}
!176 = !{i32 6, !"totalTime", i32 3, i32 424, i32 7, i32 9}
!177 = !{i32 6, !"deltaTime", i32 3, i32 428, i32 7, i32 9}
!178 = !{i32 6, !"ambientLight", i32 3, i32 432, i32 7, i32 9}
!179 = !{i32 6, !"lights", i32 3, i32 448}
!180 = !{i32 6, !"numLights", i32 3, i32 1472, i32 7, i32 4}
!181 = !{i32 1476, !182}
!182 = !{i32 6, !"gFrameConstants", i32 3, i32 0}
!183 = !{i32 1, void ()* @PS, !184}
!184 = !{!185}
!185 = !{i32 0, !2, !2}
!186 = !{[16 x i32] [i32 14, i32 4, i32 0, i32 0, i32 0, i32 0, i32 7, i32 7, i32 7, i32 0, i32 7, i32 7, i32 7, i32 0, i32 0, i32 0]}
!187 = !{void ()* @PS, !"PS", !188, !143, !201}
!188 = !{!189, !198, null}
!189 = !{!190, !192, !194, !196}
!190 = !{i32 0, !"SV_Position", i8 9, i8 3, !191, i8 4, i32 1, i8 4, i32 0, i8 0, null}
!191 = !{i32 0}
!192 = !{i32 1, !"TEXCOORD", i8 9, i8 0, !191, i8 2, i32 1, i8 3, i32 1, i8 0, !193}
!193 = !{i32 3, i32 7}
!194 = !{i32 2, !"TEXCOORD", i8 9, i8 0, !195, i8 2, i32 1, i8 3, i32 2, i8 0, !193}
!195 = !{i32 1}
!196 = !{i32 3, !"TEXCOORD", i8 9, i8 0, !197, i8 2, i32 1, i8 2, i32 3, i8 0, null}
!197 = !{i32 2}
!198 = !{!199}
!199 = !{i32 0, !"SV_Target", i8 9, i8 16, !191, i8 0, i32 1, i8 4, i32 0, i8 0, !200}
!200 = !{i32 3, i32 15}
!201 = !{i32 0, i64 1}
!202 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "vout", arg: 1, scope: !17, file: !1, line: 162, type: !20)
!203 = !DIExpression(DW_OP_bit_piece, 224, 32)
!204 = !DILocation(line: 162, column: 21, scope: !17)
!205 = !DIExpression(DW_OP_bit_piece, 256, 32)
!206 = !DIExpression(DW_OP_bit_piece, 288, 32)
!207 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "pos", arg: 3, scope: !69, file: !1, line: 136, type: !24)
!208 = !DIExpression(DW_OP_bit_piece, 0, 32)
!209 = !DILocation(line: 136, column: 65, scope: !69, inlinedAt: !210)
!210 = distinct !DILocation(line: 176, column: 22, scope: !211)
!211 = distinct !DILexicalBlock(scope: !212, file: !1, line: 171, column: 9)
!212 = distinct !DILexicalBlock(scope: !213, file: !1, line: 168, column: 5)
!213 = distinct !DILexicalBlock(scope: !214, file: !1, line: 167, column: 5)
!214 = distinct !DILexicalBlock(scope: !17, file: !1, line: 167, column: 5)
!215 = !DIExpression(DW_OP_bit_piece, 32, 32)
!216 = !DIExpression(DW_OP_bit_piece, 64, 32)
!217 = !DIExpression(DW_OP_bit_piece, 128, 32)
!218 = !DIExpression(DW_OP_bit_piece, 160, 32)
!219 = !DIExpression(DW_OP_bit_piece, 192, 32)
!220 = !DILocation(line: 164, column: 20, scope: !17)
!221 = !DILocation(line: 164, column: 55, scope: !17)
!222 = !DILocation(line: 164, column: 53, scope: !17)
!223 = !DILocation(line: 164, column: 12, scope: !17)
!224 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "color", scope: !17, file: !1, line: 164, type: !24)
!225 = !DILocation(line: 165, column: 21, scope: !17)
!226 = !DILocation(line: 165, column: 12, scope: !17)
!227 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "normal", scope: !17, file: !1, line: 165, type: !24)
!228 = !DILocation(line: 166, column: 20, scope: !17)
!229 = !DILocation(line: 166, column: 48, scope: !17)
!230 = !DILocation(line: 166, column: 12, scope: !17)
!231 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "toEye", scope: !17, file: !1, line: 166, type: !24)
!232 = !DILocation(line: 167, column: 14, scope: !214)
!233 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "i", scope: !214, file: !1, line: 167, type: !15)
!234 = !DIExpression()
!235 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "specular", arg: 1, scope: !68, file: !1, line: 99, type: !24)
!236 = !DILocation(line: 99, column: 28, scope: !68, inlinedAt: !237)
!237 = distinct !DILocation(line: 125, column: 50, scope: !59, inlinedAt: !238)
!238 = distinct !DILocation(line: 133, column: 12, scope: !41, inlinedAt: !239)
!239 = distinct !DILocation(line: 173, column: 22, scope: !211)
!240 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "result", scope: !68, file: !1, line: 101, type: !24)
!241 = !DILocation(line: 101, column: 12, scope: !68, inlinedAt: !237)
!242 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "diffuse", arg: 1, scope: !65, file: !1, line: 84, type: !24)
!243 = !DILocation(line: 84, column: 27, scope: !65, inlinedAt: !244)
!244 = distinct !DILocation(line: 125, column: 13, scope: !59, inlinedAt: !238)
!245 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "result", scope: !65, file: !1, line: 86, type: !24)
!246 = !DILocation(line: 86, column: 12, scope: !65, inlinedAt: !244)
!247 = !DILocation(line: 99, column: 28, scope: !68, inlinedAt: !248)
!248 = distinct !DILocation(line: 125, column: 50, scope: !59, inlinedAt: !249)
!249 = distinct !DILocation(line: 148, column: 12, scope: !69, inlinedAt: !210)
!250 = !DILocation(line: 101, column: 12, scope: !68, inlinedAt: !248)
!251 = !DILocation(line: 84, column: 27, scope: !65, inlinedAt: !252)
!252 = distinct !DILocation(line: 125, column: 13, scope: !59, inlinedAt: !249)
!253 = !DILocation(line: 86, column: 12, scope: !65, inlinedAt: !252)
!254 = !DILocation(line: 167, column: 41, scope: !213)
!255 = !DILocation(line: 167, column: 23, scope: !213)
!256 = !DILocation(line: 167, column: 5, scope: !214)
!257 = !DILocation(line: 169, column: 23, scope: !212)
!258 = !DILocation(line: 170, column: 43, scope: !212)
!259 = !DILocation(line: 170, column: 9, scope: !212)
!260 = !DILocation(line: 173, column: 53, scope: !211)
!261 = !DILocation(line: 173, column: 22, scope: !211)
!262 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 4, scope: !41, file: !1, line: 128, type: !24)
!263 = !DILocation(line: 128, column: 86, scope: !41, inlinedAt: !239)
!264 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 3, scope: !41, file: !1, line: 128, type: !24)
!265 = !DILocation(line: 128, column: 71, scope: !41, inlinedAt: !239)
!266 = !DILocation(line: 130, column: 30, scope: !41, inlinedAt: !239)
!267 = !DILocation(line: 130, column: 23, scope: !41, inlinedAt: !239)
!268 = !DILocation(line: 130, column: 12, scope: !41, inlinedAt: !239)
!269 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightDir", scope: !41, file: !1, line: 130, type: !24)
!270 = !DILocation(line: 131, column: 31, scope: !41, inlinedAt: !239)
!271 = !DILocation(line: 131, column: 22, scope: !41, inlinedAt: !239)
!272 = !DILocation(line: 131, column: 11, scope: !41, inlinedAt: !239)
!273 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !41, file: !1, line: 131, type: !8)
!274 = !DILocation(line: 132, column: 45, scope: !41, inlinedAt: !239)
!275 = !DILocation(line: 132, column: 37, scope: !41, inlinedAt: !239)
!276 = !DILocation(line: 132, column: 12, scope: !41, inlinedAt: !239)
!277 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightStrength", scope: !41, file: !1, line: 132, type: !24)
!278 = !DILocation(line: 133, column: 12, scope: !41, inlinedAt: !239)
!279 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 4, scope: !59, file: !1, line: 114, type: !24)
!280 = !DILocation(line: 114, column: 80, scope: !59, inlinedAt: !238)
!281 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 3, scope: !59, file: !1, line: 114, type: !24)
!282 = !DILocation(line: 114, column: 65, scope: !59, inlinedAt: !238)
!283 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightDir", arg: 2, scope: !59, file: !1, line: 114, type: !24)
!284 = !DILocation(line: 114, column: 48, scope: !59, inlinedAt: !238)
!285 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightStrength", arg: 1, scope: !59, file: !1, line: 114, type: !24)
!286 = !DILocation(line: 114, column: 26, scope: !59, inlinedAt: !238)
!287 = !DILocation(line: 116, column: 33, scope: !59, inlinedAt: !238)
!288 = !DILocation(line: 116, column: 27, scope: !59, inlinedAt: !238)
!289 = !DILocation(line: 116, column: 44, scope: !59, inlinedAt: !238)
!290 = !DILocation(line: 116, column: 17, scope: !59, inlinedAt: !238)
!291 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "m", scope: !59, file: !1, line: 116, type: !292)
!292 = !DIDerivedType(tag: DW_TAG_const_type, baseType: !8)
!293 = !DILocation(line: 117, column: 38, scope: !59, inlinedAt: !238)
!294 = !DILocation(line: 117, column: 22, scope: !59, inlinedAt: !238)
!295 = !DILocation(line: 117, column: 12, scope: !59, inlinedAt: !238)
!296 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "halfVec", scope: !59, file: !1, line: 117, type: !24)
!297 = !DILocation(line: 118, column: 27, scope: !59, inlinedAt: !238)
!298 = !DILocation(line: 118, column: 18, scope: !59, inlinedAt: !238)
!299 = !DILocation(line: 118, column: 11, scope: !59, inlinedAt: !238)
!300 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosH", scope: !59, file: !1, line: 118, type: !8)
!301 = !DILocation(line: 120, column: 32, scope: !59, inlinedAt: !238)
!302 = !DILocation(line: 120, column: 40, scope: !59, inlinedAt: !238)
!303 = !DILocation(line: 120, column: 49, scope: !59, inlinedAt: !238)
!304 = !DILocation(line: 120, column: 47, scope: !59, inlinedAt: !238)
!305 = !DILocation(line: 120, column: 11, scope: !59, inlinedAt: !238)
!306 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "roughnessFactor", scope: !59, file: !1, line: 120, type: !8)
!307 = !DILocation(line: 121, column: 47, scope: !59, inlinedAt: !238)
!308 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "r0", arg: 1, scope: !62, file: !1, line: 77, type: !24)
!309 = !DILocation(line: 77, column: 30, scope: !62, inlinedAt: !310)
!310 = distinct !DILocation(line: 121, column: 28, scope: !59, inlinedAt: !238)
!311 = !DILocation(line: 121, column: 28, scope: !59, inlinedAt: !238)
!312 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightDir", arg: 3, scope: !62, file: !1, line: 77, type: !24)
!313 = !DILocation(line: 77, column: 56, scope: !62, inlinedAt: !310)
!314 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 2, scope: !62, file: !1, line: 77, type: !24)
!315 = !DILocation(line: 77, column: 41, scope: !62, inlinedAt: !310)
!316 = !DILocation(line: 79, column: 31, scope: !62, inlinedAt: !310)
!317 = !DILocation(line: 79, column: 22, scope: !62, inlinedAt: !310)
!318 = !DILocation(line: 79, column: 11, scope: !62, inlinedAt: !310)
!319 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !62, file: !1, line: 79, type: !8)
!320 = !DILocation(line: 80, column: 20, scope: !62, inlinedAt: !310)
!321 = !DILocation(line: 80, column: 11, scope: !62, inlinedAt: !310)
!322 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "t", scope: !62, file: !1, line: 80, type: !8)
!323 = !DILocation(line: 81, column: 23, scope: !62, inlinedAt: !310)
!324 = !DILocation(line: 81, column: 34, scope: !62, inlinedAt: !310)
!325 = !DILocation(line: 81, column: 38, scope: !62, inlinedAt: !310)
!326 = !DILocation(line: 81, column: 42, scope: !62, inlinedAt: !310)
!327 = !DILocation(line: 81, column: 46, scope: !62, inlinedAt: !310)
!328 = !DILocation(line: 81, column: 29, scope: !62, inlinedAt: !310)
!329 = !DILocation(line: 81, column: 15, scope: !62, inlinedAt: !310)
!330 = !DILocation(line: 81, column: 5, scope: !62, inlinedAt: !310)
!331 = !DILocation(line: 121, column: 12, scope: !59, inlinedAt: !238)
!332 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "fresnelFactor", scope: !59, file: !1, line: 121, type: !24)
!333 = !DILocation(line: 122, column: 45, scope: !59, inlinedAt: !238)
!334 = !DILocation(line: 122, column: 12, scope: !59, inlinedAt: !238)
!335 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "specularAlbedo", scope: !59, file: !1, line: 122, type: !24)
!336 = !DILocation(line: 123, column: 55, scope: !59, inlinedAt: !238)
!337 = !DILocation(line: 123, column: 37, scope: !59, inlinedAt: !238)
!338 = !DILocation(line: 123, column: 20, scope: !59, inlinedAt: !238)
!339 = !DILocation(line: 125, column: 25, scope: !59, inlinedAt: !238)
!340 = !DILocation(line: 125, column: 13, scope: !59, inlinedAt: !238)
!341 = !DILocation(line: 87, column: 14, scope: !342, inlinedAt: !244)
!342 = distinct !DILexicalBlock(scope: !65, file: !1, line: 87, column: 5)
!343 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "i", scope: !342, file: !1, line: 87, type: !15)
!344 = !DILocation(line: 87, column: 5, scope: !342, inlinedAt: !244)
!345 = !DILocation(line: 89, column: 13, scope: !346, inlinedAt: !244)
!346 = distinct !DILexicalBlock(scope: !347, file: !1, line: 89, column: 13)
!347 = distinct !DILexicalBlock(scope: !348, file: !1, line: 88, column: 5)
!348 = distinct !DILexicalBlock(scope: !342, file: !1, line: 87, column: 5)
!349 = !DILocation(line: 89, column: 24, scope: !346, inlinedAt: !244)
!350 = !DILocation(line: 89, column: 13, scope: !347, inlinedAt: !244)
!351 = !DILocation(line: 90, column: 13, scope: !346, inlinedAt: !244)
!352 = !DILocation(line: 90, column: 23, scope: !346, inlinedAt: !244)
!353 = !DILocation(line: 91, column: 18, scope: !354, inlinedAt: !244)
!354 = distinct !DILexicalBlock(scope: !346, file: !1, line: 91, column: 18)
!355 = !DILocation(line: 91, column: 29, scope: !354, inlinedAt: !244)
!356 = !DILocation(line: 91, column: 18, scope: !346, inlinedAt: !244)
!357 = !DILocation(line: 92, column: 13, scope: !354, inlinedAt: !244)
!358 = !DILocation(line: 92, column: 23, scope: !354, inlinedAt: !244)
!359 = !DILocation(line: 94, column: 13, scope: !354, inlinedAt: !244)
!360 = !DILocation(line: 94, column: 23, scope: !354, inlinedAt: !244)
!361 = !DILocation(line: 87, column: 29, scope: !348, inlinedAt: !244)
!362 = !DILocation(line: 87, column: 23, scope: !348, inlinedAt: !244)
!363 = !DILocation(line: 96, column: 12, scope: !65, inlinedAt: !244)
!364 = !DILocation(line: 96, column: 5, scope: !65, inlinedAt: !244)
!365 = !DILocation(line: 125, column: 50, scope: !59, inlinedAt: !238)
!366 = !DILocation(line: 102, column: 14, scope: !367, inlinedAt: !237)
!367 = distinct !DILexicalBlock(scope: !68, file: !1, line: 102, column: 5)
!368 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "i", scope: !367, file: !1, line: 102, type: !15)
!369 = !DILocation(line: 102, column: 5, scope: !367, inlinedAt: !237)
!370 = !DILocation(line: 104, column: 13, scope: !371, inlinedAt: !237)
!371 = distinct !DILexicalBlock(scope: !372, file: !1, line: 104, column: 13)
!372 = distinct !DILexicalBlock(scope: !373, file: !1, line: 103, column: 5)
!373 = distinct !DILexicalBlock(scope: !367, file: !1, line: 102, column: 5)
!374 = !DILocation(line: 104, column: 25, scope: !371, inlinedAt: !237)
!375 = !DILocation(line: 104, column: 13, scope: !372, inlinedAt: !237)
!376 = !DILocation(line: 105, column: 13, scope: !371, inlinedAt: !237)
!377 = !DILocation(line: 105, column: 23, scope: !371, inlinedAt: !237)
!378 = !DILocation(line: 106, column: 18, scope: !379, inlinedAt: !237)
!379 = distinct !DILexicalBlock(scope: !371, file: !1, line: 106, column: 18)
!380 = !DILocation(line: 106, column: 30, scope: !379, inlinedAt: !237)
!381 = !DILocation(line: 106, column: 18, scope: !371, inlinedAt: !237)
!382 = !DILocation(line: 107, column: 13, scope: !379, inlinedAt: !237)
!383 = !DILocation(line: 107, column: 23, scope: !379, inlinedAt: !237)
!384 = !DILocation(line: 109, column: 13, scope: !379, inlinedAt: !237)
!385 = !DILocation(line: 109, column: 23, scope: !379, inlinedAt: !237)
!386 = !DILocation(line: 102, column: 29, scope: !373, inlinedAt: !237)
!387 = !DILocation(line: 102, column: 23, scope: !373, inlinedAt: !237)
!388 = !DILocation(line: 111, column: 12, scope: !68, inlinedAt: !237)
!389 = !DILocation(line: 111, column: 5, scope: !68, inlinedAt: !237)
!390 = !DILocation(line: 125, column: 48, scope: !59, inlinedAt: !238)
!391 = !DILocation(line: 125, column: 80, scope: !59, inlinedAt: !238)
!392 = !DILocation(line: 125, column: 5, scope: !59, inlinedAt: !238)
!393 = !DILocation(line: 133, column: 5, scope: !41, inlinedAt: !239)
!394 = !DILocation(line: 173, column: 19, scope: !211)
!395 = !DILocation(line: 174, column: 13, scope: !211)
!396 = !DILocation(line: 176, column: 47, scope: !211)
!397 = !DILocation(line: 176, column: 22, scope: !211)
!398 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 5, scope: !69, file: !1, line: 136, type: !24)
!399 = !DILocation(line: 136, column: 92, scope: !69, inlinedAt: !210)
!400 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 4, scope: !69, file: !1, line: 136, type: !24)
!401 = !DILocation(line: 136, column: 77, scope: !69, inlinedAt: !210)
!402 = !DILocation(line: 138, column: 29, scope: !69, inlinedAt: !210)
!403 = !DILocation(line: 138, column: 38, scope: !69, inlinedAt: !210)
!404 = !DILocation(line: 138, column: 12, scope: !69, inlinedAt: !210)
!405 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightVec", scope: !69, file: !1, line: 138, type: !24)
!406 = !DILocation(line: 139, column: 22, scope: !69, inlinedAt: !210)
!407 = !DILocation(line: 139, column: 11, scope: !69, inlinedAt: !210)
!408 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "distance", scope: !69, file: !1, line: 139, type: !8)
!409 = !DILocation(line: 141, column: 26, scope: !410, inlinedAt: !210)
!410 = distinct !DILexicalBlock(scope: !69, file: !1, line: 141, column: 9)
!411 = !DILocation(line: 141, column: 18, scope: !410, inlinedAt: !210)
!412 = !DILocation(line: 141, column: 9, scope: !69, inlinedAt: !210)
!413 = !DILocation(line: 142, column: 9, scope: !410, inlinedAt: !210)
!414 = !DILocation(line: 144, column: 82, scope: !69, inlinedAt: !210)
!415 = !DILocation(line: 144, column: 62, scope: !69, inlinedAt: !210)
!416 = !DILocation(line: 144, column: 25, scope: !69, inlinedAt: !210)
!417 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "falloffEnd", arg: 3, scope: !72, file: !1, line: 72, type: !8)
!418 = !DILocation(line: 72, column: 70, scope: !72, inlinedAt: !419)
!419 = distinct !DILocation(line: 144, column: 25, scope: !69, inlinedAt: !210)
!420 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "falloffStart", arg: 2, scope: !72, file: !1, line: 72, type: !8)
!421 = !DILocation(line: 72, column: 50, scope: !72, inlinedAt: !419)
!422 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "distance", arg: 1, scope: !72, file: !1, line: 72, type: !8)
!423 = !DILocation(line: 72, column: 34, scope: !72, inlinedAt: !419)
!424 = !DILocation(line: 74, column: 33, scope: !72, inlinedAt: !419)
!425 = !DILocation(line: 74, column: 59, scope: !72, inlinedAt: !419)
!426 = !DILocation(line: 74, column: 45, scope: !72, inlinedAt: !419)
!427 = !DILocation(line: 74, column: 12, scope: !72, inlinedAt: !419)
!428 = !DILocation(line: 74, column: 5, scope: !72, inlinedAt: !419)
!429 = !DILocation(line: 144, column: 11, scope: !69, inlinedAt: !210)
!430 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "attenuation", scope: !69, file: !1, line: 144, type: !8)
!431 = !DILocation(line: 145, column: 23, scope: !69, inlinedAt: !210)
!432 = !DILocation(line: 145, column: 12, scope: !69, inlinedAt: !210)
!433 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightDir", scope: !69, file: !1, line: 145, type: !24)
!434 = !DILocation(line: 146, column: 31, scope: !69, inlinedAt: !210)
!435 = !DILocation(line: 146, column: 22, scope: !69, inlinedAt: !210)
!436 = !DILocation(line: 146, column: 11, scope: !69, inlinedAt: !210)
!437 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !69, file: !1, line: 146, type: !8)
!438 = !DILocation(line: 147, column: 37, scope: !69, inlinedAt: !210)
!439 = !DILocation(line: 147, column: 59, scope: !69, inlinedAt: !210)
!440 = !DILocation(line: 147, column: 51, scope: !69, inlinedAt: !210)
!441 = !DILocation(line: 147, column: 12, scope: !69, inlinedAt: !210)
!442 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightStrength", scope: !69, file: !1, line: 147, type: !24)
!443 = !DILocation(line: 148, column: 12, scope: !69, inlinedAt: !210)
!444 = !DILocation(line: 114, column: 80, scope: !59, inlinedAt: !249)
!445 = !DILocation(line: 114, column: 65, scope: !59, inlinedAt: !249)
!446 = !DILocation(line: 114, column: 48, scope: !59, inlinedAt: !249)
!447 = !DILocation(line: 114, column: 26, scope: !59, inlinedAt: !249)
!448 = !DILocation(line: 116, column: 33, scope: !59, inlinedAt: !249)
!449 = !DILocation(line: 116, column: 27, scope: !59, inlinedAt: !249)
!450 = !DILocation(line: 116, column: 44, scope: !59, inlinedAt: !249)
!451 = !DILocation(line: 116, column: 17, scope: !59, inlinedAt: !249)
!452 = !DILocation(line: 117, column: 38, scope: !59, inlinedAt: !249)
!453 = !DILocation(line: 117, column: 22, scope: !59, inlinedAt: !249)
!454 = !DILocation(line: 117, column: 12, scope: !59, inlinedAt: !249)
!455 = !DILocation(line: 118, column: 27, scope: !59, inlinedAt: !249)
!456 = !DILocation(line: 118, column: 18, scope: !59, inlinedAt: !249)
!457 = !DILocation(line: 118, column: 11, scope: !59, inlinedAt: !249)
!458 = !DILocation(line: 120, column: 32, scope: !59, inlinedAt: !249)
!459 = !DILocation(line: 120, column: 40, scope: !59, inlinedAt: !249)
!460 = !DILocation(line: 120, column: 49, scope: !59, inlinedAt: !249)
!461 = !DILocation(line: 120, column: 47, scope: !59, inlinedAt: !249)
!462 = !DILocation(line: 120, column: 11, scope: !59, inlinedAt: !249)
!463 = !DILocation(line: 121, column: 47, scope: !59, inlinedAt: !249)
!464 = !DILocation(line: 77, column: 30, scope: !62, inlinedAt: !465)
!465 = distinct !DILocation(line: 121, column: 28, scope: !59, inlinedAt: !249)
!466 = !DILocation(line: 121, column: 28, scope: !59, inlinedAt: !249)
!467 = !DILocation(line: 77, column: 56, scope: !62, inlinedAt: !465)
!468 = !DILocation(line: 77, column: 41, scope: !62, inlinedAt: !465)
!469 = !DILocation(line: 79, column: 31, scope: !62, inlinedAt: !465)
!470 = !DILocation(line: 79, column: 22, scope: !62, inlinedAt: !465)
!471 = !DILocation(line: 79, column: 11, scope: !62, inlinedAt: !465)
!472 = !DILocation(line: 80, column: 20, scope: !62, inlinedAt: !465)
!473 = !DILocation(line: 80, column: 11, scope: !62, inlinedAt: !465)
!474 = !DILocation(line: 81, column: 23, scope: !62, inlinedAt: !465)
!475 = !DILocation(line: 81, column: 34, scope: !62, inlinedAt: !465)
!476 = !DILocation(line: 81, column: 38, scope: !62, inlinedAt: !465)
!477 = !DILocation(line: 81, column: 42, scope: !62, inlinedAt: !465)
!478 = !DILocation(line: 81, column: 46, scope: !62, inlinedAt: !465)
!479 = !DILocation(line: 81, column: 29, scope: !62, inlinedAt: !465)
!480 = !DILocation(line: 81, column: 15, scope: !62, inlinedAt: !465)
!481 = !DILocation(line: 81, column: 5, scope: !62, inlinedAt: !465)
!482 = !DILocation(line: 121, column: 12, scope: !59, inlinedAt: !249)
!483 = !DILocation(line: 122, column: 45, scope: !59, inlinedAt: !249)
!484 = !DILocation(line: 122, column: 12, scope: !59, inlinedAt: !249)
!485 = !DILocation(line: 123, column: 55, scope: !59, inlinedAt: !249)
!486 = !DILocation(line: 123, column: 37, scope: !59, inlinedAt: !249)
!487 = !DILocation(line: 123, column: 20, scope: !59, inlinedAt: !249)
!488 = !DILocation(line: 125, column: 25, scope: !59, inlinedAt: !249)
!489 = !DILocation(line: 125, column: 13, scope: !59, inlinedAt: !249)
!490 = !DILocation(line: 87, column: 14, scope: !342, inlinedAt: !252)
!491 = !DILocation(line: 87, column: 5, scope: !342, inlinedAt: !252)
!492 = !DILocation(line: 89, column: 13, scope: !346, inlinedAt: !252)
!493 = !DILocation(line: 89, column: 24, scope: !346, inlinedAt: !252)
!494 = !DILocation(line: 89, column: 13, scope: !347, inlinedAt: !252)
!495 = !DILocation(line: 90, column: 13, scope: !346, inlinedAt: !252)
!496 = !DILocation(line: 90, column: 23, scope: !346, inlinedAt: !252)
!497 = !DILocation(line: 91, column: 18, scope: !354, inlinedAt: !252)
!498 = !DILocation(line: 91, column: 29, scope: !354, inlinedAt: !252)
!499 = !DILocation(line: 91, column: 18, scope: !346, inlinedAt: !252)
!500 = !DILocation(line: 92, column: 13, scope: !354, inlinedAt: !252)
!501 = !DILocation(line: 92, column: 23, scope: !354, inlinedAt: !252)
!502 = !DILocation(line: 94, column: 13, scope: !354, inlinedAt: !252)
!503 = !DILocation(line: 94, column: 23, scope: !354, inlinedAt: !252)
!504 = !DILocation(line: 87, column: 29, scope: !348, inlinedAt: !252)
!505 = !DILocation(line: 87, column: 23, scope: !348, inlinedAt: !252)
!506 = !DILocation(line: 96, column: 12, scope: !65, inlinedAt: !252)
!507 = !DILocation(line: 96, column: 5, scope: !65, inlinedAt: !252)
!508 = !DILocation(line: 125, column: 50, scope: !59, inlinedAt: !249)
!509 = !DILocation(line: 102, column: 14, scope: !367, inlinedAt: !248)
!510 = !DILocation(line: 102, column: 5, scope: !367, inlinedAt: !248)
!511 = !DILocation(line: 104, column: 13, scope: !371, inlinedAt: !248)
!512 = !DILocation(line: 104, column: 25, scope: !371, inlinedAt: !248)
!513 = !DILocation(line: 104, column: 13, scope: !372, inlinedAt: !248)
!514 = !DILocation(line: 105, column: 13, scope: !371, inlinedAt: !248)
!515 = !DILocation(line: 105, column: 23, scope: !371, inlinedAt: !248)
!516 = !DILocation(line: 106, column: 18, scope: !379, inlinedAt: !248)
!517 = !DILocation(line: 106, column: 30, scope: !379, inlinedAt: !248)
!518 = !DILocation(line: 106, column: 18, scope: !371, inlinedAt: !248)
!519 = !DILocation(line: 107, column: 13, scope: !379, inlinedAt: !248)
!520 = !DILocation(line: 107, column: 23, scope: !379, inlinedAt: !248)
!521 = !DILocation(line: 109, column: 13, scope: !379, inlinedAt: !248)
!522 = !DILocation(line: 109, column: 23, scope: !379, inlinedAt: !248)
!523 = !DILocation(line: 102, column: 29, scope: !373, inlinedAt: !248)
!524 = !DILocation(line: 102, column: 23, scope: !373, inlinedAt: !248)
!525 = !DILocation(line: 111, column: 12, scope: !68, inlinedAt: !248)
!526 = !DILocation(line: 111, column: 5, scope: !68, inlinedAt: !248)
!527 = !DILocation(line: 125, column: 48, scope: !59, inlinedAt: !249)
!528 = !DILocation(line: 125, column: 80, scope: !59, inlinedAt: !249)
!529 = !DILocation(line: 125, column: 5, scope: !59, inlinedAt: !249)
!530 = !DILocation(line: 148, column: 5, scope: !69, inlinedAt: !210)
!531 = !DILocation(line: 149, column: 1, scope: !69, inlinedAt: !210)
!532 = !DILocation(line: 176, column: 19, scope: !211)
!533 = !DILocation(line: 177, column: 13, scope: !211)
!534 = !DILocation(line: 179, column: 13, scope: !211)
!535 = !DILocation(line: 181, column: 5, scope: !212)
!536 = !DILocation(line: 167, column: 53, scope: !213)
!537 = !DILocation(line: 182, column: 5, scope: !17)
