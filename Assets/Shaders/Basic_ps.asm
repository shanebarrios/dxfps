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
; shader debug name: 1961830b451ab2bd3f7d903e0ffc270e.pdb
; shader hash: 1961830b451ab2bd3f7d903e0ffc270e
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

define void @PS() {
  %gFrameConstants_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 1, i32 2, i1 false), !dbg !198 ; line:132 col:21  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %gMaterial_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 0, i32 1, i1 false), !dbg !198 ; line:132 col:21  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 0, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !199, metadata !200), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 224, 32) func:"PS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 1, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !199, metadata !201), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 256, 32) func:"PS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 2, i32 0, i8 2, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !199, metadata !202), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 288, 32) func:"PS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !203, metadata !204), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  %5 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !203, metadata !211), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  %6 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef), !dbg !198 ; line:132 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !203, metadata !212), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !199, metadata !200), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 224, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !199, metadata !201), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 256, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !199, metadata !202), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 288, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !199, metadata !213), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !199, metadata !214), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !199, metadata !215), !dbg !198 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"PS"
  %7 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 27), !dbg !216 ; line:134 col:20  ; CBufferLoadLegacy(handle,regIndex)
  %8 = extractvalue %dx.types.CBufRet.f32 %7, 0, !dbg !216 ; line:134 col:20
  %9 = extractvalue %dx.types.CBufRet.f32 %7, 1, !dbg !216 ; line:134 col:20
  %10 = extractvalue %dx.types.CBufRet.f32 %7, 2, !dbg !216 ; line:134 col:20
  %11 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !217 ; line:134 col:55  ; CBufferLoadLegacy(handle,regIndex)
  %12 = extractvalue %dx.types.CBufRet.f32 %11, 0, !dbg !217 ; line:134 col:55
  %13 = extractvalue %dx.types.CBufRet.f32 %11, 1, !dbg !217 ; line:134 col:55
  %14 = extractvalue %dx.types.CBufRet.f32 %11, 2, !dbg !217 ; line:134 col:55
  %.i0 = fmul fast float %8, %12, !dbg !218 ; line:134 col:53
  %.i1 = fmul fast float %9, %13, !dbg !218 ; line:134 col:53
  %.i2 = fmul fast float %10, %14, !dbg !218 ; line:134 col:53
  %15 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !219 ; line:134 col:12
  call void @llvm.dbg.value(metadata float %.i0, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i1, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i2, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %16 = call float @dx.op.dot3.f32(i32 55, float %1, float %2, float %3, float %1, float %2, float %3), !dbg !221 ; line:135 col:21  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt3 = call float @dx.op.unary.f32(i32 25, float %16), !dbg !221 ; line:135 col:21  ; Rsqrt(value)
  %.i012 = fmul fast float %1, %Rsqrt3, !dbg !221 ; line:135 col:21
  %.i113 = fmul fast float %2, %Rsqrt3, !dbg !221 ; line:135 col:21
  %.i214 = fmul fast float %3, %Rsqrt3, !dbg !221 ; line:135 col:21
  %17 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !222 ; line:135 col:12
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !223, metadata !204), !dbg !222 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !223, metadata !211), !dbg !222 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !223, metadata !212), !dbg !222 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %18 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 24), !dbg !224 ; line:136 col:20  ; CBufferLoadLegacy(handle,regIndex)
  %19 = extractvalue %dx.types.CBufRet.f32 %18, 0, !dbg !224 ; line:136 col:20
  %20 = extractvalue %dx.types.CBufRet.f32 %18, 1, !dbg !224 ; line:136 col:20
  %21 = extractvalue %dx.types.CBufRet.f32 %18, 2, !dbg !224 ; line:136 col:20
  %.i015 = fsub fast float %19, %4, !dbg !225 ; line:136 col:48
  %.i116 = fsub fast float %20, %5, !dbg !225 ; line:136 col:48
  %.i217 = fsub fast float %21, %6, !dbg !225 ; line:136 col:48
  %22 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !226 ; line:136 col:12
  call void @llvm.dbg.value(metadata float %.i015, i64 0, metadata !227, metadata !204), !dbg !226 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i116, i64 0, metadata !227, metadata !211), !dbg !226 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i217, i64 0, metadata !227, metadata !212), !dbg !226 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %23 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !228 ; line:137 col:14
  call void @llvm.dbg.value(metadata i32 0, i64 0, metadata !229, metadata !230), !dbg !228 ; var:"i" !DIExpression() func:"PS"
  %24 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 92), !dbg !231 ; line:137 col:41  ; CBufferLoadLegacy(handle,regIndex)
  %25 = extractvalue %dx.types.CBufRet.i32 %24, 0, !dbg !231 ; line:137 col:41
  %26 = icmp slt i32 0, %25, !dbg !232 ; line:137 col:23
  br i1 %26, label %.lr.ph, label %200, !dbg !233 ; line:137 col:5

.lr.ph:                                           ; preds = %0
  br label %27, !dbg !233 ; line:137 col:5

; <label>:27                                      ; preds = %192, %.lr.ph
  %color.0.i0 = phi float [ %.i0, %.lr.ph ], [ %color.1.i0, %192 ]
  %color.0.i1 = phi float [ %.i1, %.lr.ph ], [ %color.1.i1, %192 ]
  %color.0.i2 = phi float [ %.i2, %.lr.ph ], [ %color.1.i2, %192 ]
  %i.0 = phi i32 [ 0, %.lr.ph ], [ %193, %192 ]
  call void @llvm.dbg.value(metadata i32 %i.0, i64 0, metadata !229, metadata !230), !dbg !228 ; var:"i" !DIExpression() func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i0, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i1, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.0.i2, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %28 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !234 ; line:139 col:23
  %29 = mul i32 %i.0, 4, !dbg !235 ; line:140 col:43
  %30 = add i32 28, %29, !dbg !235 ; line:140 col:43
  %31 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %30), !dbg !235 ; line:140 col:43  ; CBufferLoadLegacy(handle,regIndex)
  %32 = extractvalue %dx.types.CBufRet.i32 %31, 0, !dbg !235 ; line:140 col:43
  switch i32 %32, label %190 [
    i32 0, label %33
    i32 1, label %95
  ], !dbg !236 ; line:140 col:9

; <label>:33                                      ; preds = %27
  %34 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !237 ; line:143 col:53
  %35 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !238 ; line:143 col:22
  %36 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !238 ; line:143 col:22
  call void @llvm.dbg.value(metadata float %.i015, i64 0, metadata !239, metadata !204), !dbg !240 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i116, i64 0, metadata !239, metadata !211), !dbg !240 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i217, i64 0, metadata !239, metadata !212), !dbg !240 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !242, metadata !204), !dbg !243 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !242, metadata !211), !dbg !243 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !242, metadata !212), !dbg !243 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %37 = mul i32 %i.0, 4, !dbg !244 ; line:100 col:30
  %38 = add i32 28, %37, !dbg !244 ; line:100 col:30
  %39 = add i32 %38, 2, !dbg !244 ; line:100 col:30
  %40 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %39), !dbg !244 ; line:100 col:30  ; CBufferLoadLegacy(handle,regIndex)
  %41 = extractvalue %dx.types.CBufRet.f32 %40, 0, !dbg !244 ; line:100 col:30
  %42 = extractvalue %dx.types.CBufRet.f32 %40, 1, !dbg !244 ; line:100 col:30
  %43 = extractvalue %dx.types.CBufRet.f32 %40, 2, !dbg !244 ; line:100 col:30
  %.i019 = fsub fast float -0.000000e+00, %41, !dbg !245 ; line:100 col:23
  %.i121 = fsub fast float -0.000000e+00, %42, !dbg !245 ; line:100 col:23
  %.i223 = fsub fast float -0.000000e+00, %43, !dbg !245 ; line:100 col:23
  %44 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !246 ; line:100 col:12
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !247, metadata !204), !dbg !246 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i121, i64 0, metadata !247, metadata !211), !dbg !246 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i223, i64 0, metadata !247, metadata !212), !dbg !246 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %45 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i019, float %.i121, float %.i223), !dbg !248 ; line:101 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate9 = call float @dx.op.unary.f32(i32 7, float %45), !dbg !249 ; line:101 col:22  ; Saturate(value)
  %46 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !250 ; line:101 col:11
  call void @llvm.dbg.value(metadata float %Saturate9, i64 0, metadata !251, metadata !230), !dbg !250 ; var:"cosTheta" !DIExpression() func:"ComputeDirectionalLight"
  %47 = mul i32 %i.0, 4, !dbg !252 ; line:102 col:45
  %48 = add i32 28, %47, !dbg !252 ; line:102 col:45
  %49 = add i32 %48, 1, !dbg !252 ; line:102 col:45
  %50 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %49), !dbg !252 ; line:102 col:45  ; CBufferLoadLegacy(handle,regIndex)
  %51 = extractvalue %dx.types.CBufRet.f32 %50, 0, !dbg !252 ; line:102 col:45
  %52 = extractvalue %dx.types.CBufRet.f32 %50, 1, !dbg !252 ; line:102 col:45
  %53 = extractvalue %dx.types.CBufRet.f32 %50, 2, !dbg !252 ; line:102 col:45
  %.i024 = fmul fast float %Saturate9, %51, !dbg !253 ; line:102 col:37
  %.i125 = fmul fast float %Saturate9, %52, !dbg !253 ; line:102 col:37
  %.i226 = fmul fast float %Saturate9, %53, !dbg !253 ; line:102 col:37
  %54 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !254 ; line:102 col:12
  call void @llvm.dbg.value(metadata float %.i024, i64 0, metadata !255, metadata !204), !dbg !254 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i125, i64 0, metadata !255, metadata !211), !dbg !254 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputeDirectionalLight"
  call void @llvm.dbg.value(metadata float %.i226, i64 0, metadata !255, metadata !212), !dbg !254 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputeDirectionalLight"
  %55 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !256 ; line:103 col:12
  %56 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !256 ; line:103 col:12
  call void @llvm.dbg.value(metadata float %.i015, i64 0, metadata !257, metadata !204), !dbg !258 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i116, i64 0, metadata !257, metadata !211), !dbg !258 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i217, i64 0, metadata !257, metadata !212), !dbg !258 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !260, metadata !204), !dbg !261 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !260, metadata !211), !dbg !261 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !260, metadata !212), !dbg !261 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !262, metadata !204), !dbg !263 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i121, i64 0, metadata !262, metadata !211), !dbg !263 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i223, i64 0, metadata !262, metadata !212), !dbg !263 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i024, i64 0, metadata !264, metadata !204), !dbg !265 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i125, i64 0, metadata !264, metadata !211), !dbg !265 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i226, i64 0, metadata !264, metadata !212), !dbg !265 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %57 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !266 ; line:86 col:33  ; CBufferLoadLegacy(handle,regIndex)
  %58 = extractvalue %dx.types.CBufRet.f32 %57, 3, !dbg !266 ; line:86 col:33
  %59 = fsub fast float 1.000000e+00, %58, !dbg !267 ; line:86 col:27
  %60 = fmul fast float %59, 2.560000e+02, !dbg !268 ; line:86 col:44
  %61 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !269 ; line:86 col:17
  call void @llvm.dbg.value(metadata float %60, i64 0, metadata !270, metadata !230), !dbg !269 ; var:"m" !DIExpression() func:"BlinnPhong"
  %.i027 = fadd fast float %.i015, %.i019, !dbg !272 ; line:87 col:38
  %.i128 = fadd fast float %.i116, %.i121, !dbg !272 ; line:87 col:38
  %.i229 = fadd fast float %.i217, %.i223, !dbg !272 ; line:87 col:38
  %62 = call float @dx.op.dot3.f32(i32 55, float %.i027, float %.i128, float %.i229, float %.i027, float %.i128, float %.i229), !dbg !273 ; line:87 col:22  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt2 = call float @dx.op.unary.f32(i32 25, float %62), !dbg !273 ; line:87 col:22  ; Rsqrt(value)
  %.i030 = fmul fast float %.i027, %Rsqrt2, !dbg !273 ; line:87 col:22
  %.i131 = fmul fast float %.i128, %Rsqrt2, !dbg !273 ; line:87 col:22
  %.i232 = fmul fast float %.i229, %Rsqrt2, !dbg !273 ; line:87 col:22
  %63 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !274 ; line:87 col:12
  call void @llvm.dbg.value(metadata float %.i030, i64 0, metadata !275, metadata !204), !dbg !274 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i131, i64 0, metadata !275, metadata !211), !dbg !274 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i232, i64 0, metadata !275, metadata !212), !dbg !274 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %64 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i030, float %.i131, float %.i232), !dbg !276 ; line:88 col:27  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate8 = call float @dx.op.unary.f32(i32 7, float %64), !dbg !277 ; line:88 col:18  ; Saturate(value)
  %65 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !278 ; line:88 col:11
  call void @llvm.dbg.value(metadata float %Saturate8, i64 0, metadata !279, metadata !230), !dbg !278 ; var:"cosH" !DIExpression() func:"BlinnPhong"
  %66 = fadd fast float %60, 8.000000e+00, !dbg !280 ; line:90 col:32
  %67 = fdiv fast float %66, 8.000000e+00, !dbg !281 ; line:90 col:40
  %Log10 = call float @dx.op.unary.f32(i32 23, float %Saturate8), !dbg !282 ; line:90 col:49  ; Log(value)
  %68 = fmul fast float %Log10, %60, !dbg !282 ; line:90 col:49
  %Exp11 = call float @dx.op.unary.f32(i32 21, float %68), !dbg !282 ; line:90 col:49  ; Exp(value)
  %69 = fmul fast float %67, %Exp11, !dbg !283 ; line:90 col:47
  %70 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !284 ; line:90 col:11
  call void @llvm.dbg.value(metadata float %69, i64 0, metadata !285, metadata !230), !dbg !284 ; var:"roughnessFactor" !DIExpression() func:"BlinnPhong"
  %71 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !286 ; line:91 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %72 = extractvalue %dx.types.CBufRet.f32 %71, 0, !dbg !286 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %72, i64 0, metadata !287, metadata !204), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  %73 = extractvalue %dx.types.CBufRet.f32 %71, 1, !dbg !286 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %73, i64 0, metadata !287, metadata !211), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  %74 = extractvalue %dx.types.CBufRet.f32 %71, 2, !dbg !286 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %74, i64 0, metadata !287, metadata !212), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %75 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !290 ; line:91 col:28
  call void @llvm.dbg.value(metadata float %.i019, i64 0, metadata !291, metadata !204), !dbg !292 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i121, i64 0, metadata !291, metadata !211), !dbg !292 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i223, i64 0, metadata !291, metadata !212), !dbg !292 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !293, metadata !204), !dbg !294 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !293, metadata !211), !dbg !294 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !293, metadata !212), !dbg !294 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %72, i64 0, metadata !287, metadata !204), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %73, i64 0, metadata !287, metadata !211), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %74, i64 0, metadata !287, metadata !212), !dbg !288 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %76 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i019, float %.i121, float %.i223), !dbg !295 ; line:79 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate7 = call float @dx.op.unary.f32(i32 7, float %76), !dbg !296 ; line:79 col:22  ; Saturate(value)
  %77 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !297 ; line:79 col:11
  call void @llvm.dbg.value(metadata float %Saturate7, i64 0, metadata !298, metadata !230), !dbg !297 ; var:"cosTheta" !DIExpression() func:"SchlickFresnel"
  %78 = fsub fast float 1.000000e+00, %Saturate7, !dbg !299 ; line:80 col:20
  %79 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !300 ; line:80 col:11
  call void @llvm.dbg.value(metadata float %78, i64 0, metadata !301, metadata !230), !dbg !300 ; var:"t" !DIExpression() func:"SchlickFresnel"
  %.i034 = fsub fast float 1.000000e+00, %72, !dbg !302 ; line:81 col:23
  %.i136 = fsub fast float 1.000000e+00, %73, !dbg !302 ; line:81 col:23
  %.i238 = fsub fast float 1.000000e+00, %74, !dbg !302 ; line:81 col:23
  %80 = fmul fast float %78, %78, !dbg !303 ; line:81 col:34
  %81 = fmul fast float %80, %78, !dbg !304 ; line:81 col:38
  %82 = fmul fast float %81, %78, !dbg !305 ; line:81 col:42
  %83 = fmul fast float %82, %78, !dbg !306 ; line:81 col:46
  %.i039 = fmul fast float %.i034, %83, !dbg !307 ; line:81 col:29
  %.i140 = fmul fast float %.i136, %83, !dbg !307 ; line:81 col:29
  %.i241 = fmul fast float %.i238, %83, !dbg !307 ; line:81 col:29
  %.i042 = fadd fast float %72, %.i039, !dbg !308 ; line:81 col:15
  %.i143 = fadd fast float %73, %.i140, !dbg !308 ; line:81 col:15
  %.i244 = fadd fast float %74, %.i241, !dbg !308 ; line:81 col:15
  %84 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !309 ; line:81 col:5
  %85 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !310 ; line:91 col:12
  call void @llvm.dbg.value(metadata float %.i042, i64 0, metadata !311, metadata !204), !dbg !310 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i143, i64 0, metadata !311, metadata !211), !dbg !310 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i244, i64 0, metadata !311, metadata !212), !dbg !310 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i045 = fmul fast float %69, %.i042, !dbg !312 ; line:92 col:45
  %.i146 = fmul fast float %69, %.i143, !dbg !312 ; line:92 col:45
  %.i247 = fmul fast float %69, %.i244, !dbg !312 ; line:92 col:45
  %86 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !313 ; line:92 col:12
  call void @llvm.dbg.value(metadata float %.i045, i64 0, metadata !314, metadata !204), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i146, i64 0, metadata !314, metadata !211), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i247, i64 0, metadata !314, metadata !212), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i049 = fadd fast float %.i045, 1.000000e+00, !dbg !315 ; line:93 col:55
  %.i151 = fadd fast float %.i146, 1.000000e+00, !dbg !315 ; line:93 col:55
  %.i253 = fadd fast float %.i247, 1.000000e+00, !dbg !315 ; line:93 col:55
  %.i054 = fdiv fast float %.i045, %.i049, !dbg !316 ; line:93 col:37
  %.i155 = fdiv fast float %.i146, %.i151, !dbg !316 ; line:93 col:37
  %.i256 = fdiv fast float %.i247, %.i253, !dbg !316 ; line:93 col:37
  %87 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !317 ; line:93 col:20
  call void @llvm.dbg.value(metadata float %.i054, i64 0, metadata !314, metadata !204), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i155, i64 0, metadata !314, metadata !211), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i256, i64 0, metadata !314, metadata !212), !dbg !313 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %88 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !318 ; line:95 col:13  ; CBufferLoadLegacy(handle,regIndex)
  %89 = extractvalue %dx.types.CBufRet.f32 %88, 0, !dbg !318 ; line:95 col:13
  %90 = extractvalue %dx.types.CBufRet.f32 %88, 1, !dbg !318 ; line:95 col:13
  %91 = extractvalue %dx.types.CBufRet.f32 %88, 2, !dbg !318 ; line:95 col:13
  %.i057 = fadd fast float %89, %.i054, !dbg !319 ; line:95 col:35
  %.i158 = fadd fast float %90, %.i155, !dbg !319 ; line:95 col:35
  %.i259 = fadd fast float %91, %.i256, !dbg !319 ; line:95 col:35
  %.i060 = fmul fast float %.i057, %.i024, !dbg !320 ; line:95 col:53
  %.i161 = fmul fast float %.i158, %.i125, !dbg !320 ; line:95 col:53
  %.i262 = fmul fast float %.i259, %.i226, !dbg !320 ; line:95 col:53
  %92 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !321 ; line:95 col:5
  %93 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !322 ; line:103 col:5
  %.i063 = fadd fast float %color.0.i0, %.i060, !dbg !323 ; line:143 col:19
  %.i164 = fadd fast float %color.0.i1, %.i161, !dbg !323 ; line:143 col:19
  %.i265 = fadd fast float %color.0.i2, %.i262, !dbg !323 ; line:143 col:19
  %94 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !323 ; line:143 col:19
  call void @llvm.dbg.value(metadata float %.i063, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i164, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i265, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %191, !dbg !324 ; line:144 col:13

; <label>:95                                      ; preds = %27
  %96 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !325 ; line:146 col:47
  %97 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !326 ; line:146 col:22
  %98 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !326 ; line:146 col:22
  call void @llvm.dbg.value(metadata float %.i015, i64 0, metadata !327, metadata !204), !dbg !328 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i116, i64 0, metadata !327, metadata !211), !dbg !328 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i217, i64 0, metadata !327, metadata !212), !dbg !328 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !329, metadata !204), !dbg !330 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !329, metadata !211), !dbg !330 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !329, metadata !212), !dbg !330 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !203, metadata !204), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !203, metadata !211), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !203, metadata !212), !dbg !205 ; var:"pos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %99 = mul i32 %i.0, 4, !dbg !331 ; line:108 col:29
  %100 = add i32 28, %99, !dbg !331 ; line:108 col:29
  %101 = add i32 %100, 3, !dbg !331 ; line:108 col:29
  %102 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %101), !dbg !331 ; line:108 col:29  ; CBufferLoadLegacy(handle,regIndex)
  %103 = extractvalue %dx.types.CBufRet.f32 %102, 0, !dbg !331 ; line:108 col:29
  %104 = extractvalue %dx.types.CBufRet.f32 %102, 1, !dbg !331 ; line:108 col:29
  %105 = extractvalue %dx.types.CBufRet.f32 %102, 2, !dbg !331 ; line:108 col:29
  %.i066 = fsub fast float %103, %4, !dbg !332 ; line:108 col:38
  %.i167 = fsub fast float %104, %5, !dbg !332 ; line:108 col:38
  %.i268 = fsub fast float %105, %6, !dbg !332 ; line:108 col:38
  %106 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !333 ; line:108 col:12
  call void @llvm.dbg.value(metadata float %.i066, i64 0, metadata !334, metadata !204), !dbg !333 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i167, i64 0, metadata !334, metadata !211), !dbg !333 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i268, i64 0, metadata !334, metadata !212), !dbg !333 ; var:"lightVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %107 = fmul fast float %.i066, %.i066, !dbg !335 ; line:109 col:22
  %108 = fmul fast float %.i167, %.i167, !dbg !335 ; line:109 col:22
  %109 = fadd fast float %107, %108, !dbg !335 ; line:109 col:22
  %110 = fmul fast float %.i268, %.i268, !dbg !335 ; line:109 col:22
  %111 = fadd fast float %109, %110, !dbg !335 ; line:109 col:22
  %Sqrt = call float @dx.op.unary.f32(i32 24, float %111), !dbg !335 ; line:109 col:22  ; Sqrt(value)
  %112 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !336 ; line:109 col:11
  call void @llvm.dbg.value(metadata float %Sqrt, i64 0, metadata !337, metadata !230), !dbg !336 ; var:"distance" !DIExpression() func:"ComputePointLight"
  %113 = mul i32 %i.0, 4, !dbg !338 ; line:111 col:26
  %114 = add i32 28, %113, !dbg !338 ; line:111 col:26
  %115 = add i32 %114, 2, !dbg !338 ; line:111 col:26
  %116 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %115), !dbg !338 ; line:111 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %117 = extractvalue %dx.types.CBufRet.f32 %116, 3, !dbg !338 ; line:111 col:26
  %118 = fcmp fast ogt float %Sqrt, %117, !dbg !340 ; line:111 col:18
  br i1 %118, label %119, label %120, !dbg !341 ; line:111 col:9

; <label>:119                                     ; preds = %95
  br label %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", !dbg !342 ; line:112 col:9

; <label>:120                                     ; preds = %95
  %121 = mul i32 %i.0, 4, !dbg !343 ; line:114 col:82
  %122 = add i32 28, %121, !dbg !343 ; line:114 col:82
  %123 = add i32 %122, 2, !dbg !343 ; line:114 col:82
  %124 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %123), !dbg !343 ; line:114 col:82  ; CBufferLoadLegacy(handle,regIndex)
  %125 = extractvalue %dx.types.CBufRet.f32 %124, 3, !dbg !343 ; line:114 col:82
  %126 = mul i32 %i.0, 4, !dbg !344 ; line:114 col:62
  %127 = add i32 28, %126, !dbg !344 ; line:114 col:62
  %128 = add i32 %127, 1, !dbg !344 ; line:114 col:62
  %129 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %128), !dbg !344 ; line:114 col:62  ; CBufferLoadLegacy(handle,regIndex)
  %130 = extractvalue %dx.types.CBufRet.f32 %129, 3, !dbg !344 ; line:114 col:62
  %131 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !345 ; line:114 col:25
  call void @llvm.dbg.value(metadata float %125, i64 0, metadata !346, metadata !230), !dbg !347 ; var:"falloffEnd" !DIExpression() func:"CalculateAttenuation"
  call void @llvm.dbg.value(metadata float %130, i64 0, metadata !349, metadata !230), !dbg !350 ; var:"falloffStart" !DIExpression() func:"CalculateAttenuation"
  call void @llvm.dbg.value(metadata float %Sqrt, i64 0, metadata !351, metadata !230), !dbg !352 ; var:"distance" !DIExpression() func:"CalculateAttenuation"
  %132 = fsub fast float %125, %Sqrt, !dbg !353 ; line:74 col:33
  %133 = fsub fast float %125, %130, !dbg !354 ; line:74 col:59
  %134 = fdiv fast float %132, %133, !dbg !355 ; line:74 col:45
  %Saturate6 = call float @dx.op.unary.f32(i32 7, float %134), !dbg !356 ; line:74 col:12  ; Saturate(value)
  %135 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !357 ; line:74 col:5
  %136 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !358 ; line:114 col:11
  call void @llvm.dbg.value(metadata float %Saturate6, i64 0, metadata !359, metadata !230), !dbg !358 ; var:"attenuation" !DIExpression() func:"ComputePointLight"
  %137 = call float @dx.op.dot3.f32(i32 55, float %.i066, float %.i167, float %.i268, float %.i066, float %.i167, float %.i268), !dbg !360 ; line:115 col:23  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt1 = call float @dx.op.unary.f32(i32 25, float %137), !dbg !360 ; line:115 col:23  ; Rsqrt(value)
  %.i069 = fmul fast float %.i066, %Rsqrt1, !dbg !360 ; line:115 col:23
  %.i170 = fmul fast float %.i167, %Rsqrt1, !dbg !360 ; line:115 col:23
  %.i271 = fmul fast float %.i268, %Rsqrt1, !dbg !360 ; line:115 col:23
  %138 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !361 ; line:115 col:12
  call void @llvm.dbg.value(metadata float %.i069, i64 0, metadata !362, metadata !204), !dbg !361 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i170, i64 0, metadata !362, metadata !211), !dbg !361 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i271, i64 0, metadata !362, metadata !212), !dbg !361 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %139 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i069, float %.i170, float %.i271), !dbg !363 ; line:116 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate5 = call float @dx.op.unary.f32(i32 7, float %139), !dbg !364 ; line:116 col:22  ; Saturate(value)
  %140 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !365 ; line:116 col:11
  call void @llvm.dbg.value(metadata float %Saturate5, i64 0, metadata !366, metadata !230), !dbg !365 ; var:"cosTheta" !DIExpression() func:"ComputePointLight"
  %141 = fmul fast float %Saturate5, %Saturate6, !dbg !367 ; line:117 col:37
  %142 = mul i32 %i.0, 4, !dbg !368 ; line:117 col:59
  %143 = add i32 28, %142, !dbg !368 ; line:117 col:59
  %144 = add i32 %143, 1, !dbg !368 ; line:117 col:59
  %145 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 %144), !dbg !368 ; line:117 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %146 = extractvalue %dx.types.CBufRet.f32 %145, 0, !dbg !368 ; line:117 col:59
  %147 = extractvalue %dx.types.CBufRet.f32 %145, 1, !dbg !368 ; line:117 col:59
  %148 = extractvalue %dx.types.CBufRet.f32 %145, 2, !dbg !368 ; line:117 col:59
  %.i072 = fmul fast float %141, %146, !dbg !369 ; line:117 col:51
  %.i173 = fmul fast float %141, %147, !dbg !369 ; line:117 col:51
  %.i274 = fmul fast float %141, %148, !dbg !369 ; line:117 col:51
  %149 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !370 ; line:117 col:12
  call void @llvm.dbg.value(metadata float %.i072, i64 0, metadata !371, metadata !204), !dbg !370 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i173, i64 0, metadata !371, metadata !211), !dbg !370 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"ComputePointLight"
  call void @llvm.dbg.value(metadata float %.i274, i64 0, metadata !371, metadata !212), !dbg !370 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"ComputePointLight"
  %150 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !372 ; line:118 col:12
  %151 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !372 ; line:118 col:12
  call void @llvm.dbg.value(metadata float %.i015, i64 0, metadata !257, metadata !204), !dbg !373 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i116, i64 0, metadata !257, metadata !211), !dbg !373 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i217, i64 0, metadata !257, metadata !212), !dbg !373 ; var:"toEye" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !260, metadata !204), !dbg !375 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !260, metadata !211), !dbg !375 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !260, metadata !212), !dbg !375 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i069, i64 0, metadata !262, metadata !204), !dbg !376 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i170, i64 0, metadata !262, metadata !211), !dbg !376 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i271, i64 0, metadata !262, metadata !212), !dbg !376 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i072, i64 0, metadata !264, metadata !204), !dbg !377 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i173, i64 0, metadata !264, metadata !211), !dbg !377 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i274, i64 0, metadata !264, metadata !212), !dbg !377 ; var:"lightStrength" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %152 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !378 ; line:86 col:33  ; CBufferLoadLegacy(handle,regIndex)
  %153 = extractvalue %dx.types.CBufRet.f32 %152, 3, !dbg !378 ; line:86 col:33
  %154 = fsub fast float 1.000000e+00, %153, !dbg !379 ; line:86 col:27
  %155 = fmul fast float %154, 2.560000e+02, !dbg !380 ; line:86 col:44
  %156 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !381 ; line:86 col:17
  call void @llvm.dbg.value(metadata float %155, i64 0, metadata !270, metadata !230), !dbg !381 ; var:"m" !DIExpression() func:"BlinnPhong"
  %.i075 = fadd fast float %.i015, %.i069, !dbg !382 ; line:87 col:38
  %.i176 = fadd fast float %.i116, %.i170, !dbg !382 ; line:87 col:38
  %.i277 = fadd fast float %.i217, %.i271, !dbg !382 ; line:87 col:38
  %157 = call float @dx.op.dot3.f32(i32 55, float %.i075, float %.i176, float %.i277, float %.i075, float %.i176, float %.i277), !dbg !383 ; line:87 col:22  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt = call float @dx.op.unary.f32(i32 25, float %157), !dbg !383 ; line:87 col:22  ; Rsqrt(value)
  %.i078 = fmul fast float %.i075, %Rsqrt, !dbg !383 ; line:87 col:22
  %.i179 = fmul fast float %.i176, %Rsqrt, !dbg !383 ; line:87 col:22
  %.i280 = fmul fast float %.i277, %Rsqrt, !dbg !383 ; line:87 col:22
  %158 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !384 ; line:87 col:12
  call void @llvm.dbg.value(metadata float %.i078, i64 0, metadata !275, metadata !204), !dbg !384 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i179, i64 0, metadata !275, metadata !211), !dbg !384 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i280, i64 0, metadata !275, metadata !212), !dbg !384 ; var:"halfVec" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %159 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i078, float %.i179, float %.i280), !dbg !385 ; line:88 col:27  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate4 = call float @dx.op.unary.f32(i32 7, float %159), !dbg !386 ; line:88 col:18  ; Saturate(value)
  %160 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !387 ; line:88 col:11
  call void @llvm.dbg.value(metadata float %Saturate4, i64 0, metadata !279, metadata !230), !dbg !387 ; var:"cosH" !DIExpression() func:"BlinnPhong"
  %161 = fadd fast float %155, 8.000000e+00, !dbg !388 ; line:90 col:32
  %162 = fdiv fast float %161, 8.000000e+00, !dbg !389 ; line:90 col:40
  %Log = call float @dx.op.unary.f32(i32 23, float %Saturate4), !dbg !390 ; line:90 col:49  ; Log(value)
  %163 = fmul fast float %Log, %155, !dbg !390 ; line:90 col:49
  %Exp = call float @dx.op.unary.f32(i32 21, float %163), !dbg !390 ; line:90 col:49  ; Exp(value)
  %164 = fmul fast float %162, %Exp, !dbg !391 ; line:90 col:47
  %165 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !392 ; line:90 col:11
  call void @llvm.dbg.value(metadata float %164, i64 0, metadata !285, metadata !230), !dbg !392 ; var:"roughnessFactor" !DIExpression() func:"BlinnPhong"
  %166 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 1), !dbg !393 ; line:91 col:47  ; CBufferLoadLegacy(handle,regIndex)
  %167 = extractvalue %dx.types.CBufRet.f32 %166, 0, !dbg !393 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %167, i64 0, metadata !287, metadata !204), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  %168 = extractvalue %dx.types.CBufRet.f32 %166, 1, !dbg !393 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %168, i64 0, metadata !287, metadata !211), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  %169 = extractvalue %dx.types.CBufRet.f32 %166, 2, !dbg !393 ; line:91 col:47
  call void @llvm.dbg.value(metadata float %169, i64 0, metadata !287, metadata !212), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %170 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !396 ; line:91 col:28
  call void @llvm.dbg.value(metadata float %.i069, i64 0, metadata !291, metadata !204), !dbg !397 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i170, i64 0, metadata !291, metadata !211), !dbg !397 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i271, i64 0, metadata !291, metadata !212), !dbg !397 ; var:"lightDir" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i012, i64 0, metadata !293, metadata !204), !dbg !398 ; var:"normal" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i113, i64 0, metadata !293, metadata !211), !dbg !398 ; var:"normal" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %.i214, i64 0, metadata !293, metadata !212), !dbg !398 ; var:"normal" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %167, i64 0, metadata !287, metadata !204), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 0, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %168, i64 0, metadata !287, metadata !211), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 32, 32) func:"SchlickFresnel"
  call void @llvm.dbg.value(metadata float %169, i64 0, metadata !287, metadata !212), !dbg !394 ; var:"r0" !DIExpression(DW_OP_bit_piece, 64, 32) func:"SchlickFresnel"
  %171 = call float @dx.op.dot3.f32(i32 55, float %.i012, float %.i113, float %.i214, float %.i069, float %.i170, float %.i271), !dbg !399 ; line:79 col:31  ; Dot3(ax,ay,az,bx,by,bz)
  %Saturate = call float @dx.op.unary.f32(i32 7, float %171), !dbg !400 ; line:79 col:22  ; Saturate(value)
  %172 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !401 ; line:79 col:11
  call void @llvm.dbg.value(metadata float %Saturate, i64 0, metadata !298, metadata !230), !dbg !401 ; var:"cosTheta" !DIExpression() func:"SchlickFresnel"
  %173 = fsub fast float 1.000000e+00, %Saturate, !dbg !402 ; line:80 col:20
  %174 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !403 ; line:80 col:11
  call void @llvm.dbg.value(metadata float %173, i64 0, metadata !301, metadata !230), !dbg !403 ; var:"t" !DIExpression() func:"SchlickFresnel"
  %.i082 = fsub fast float 1.000000e+00, %167, !dbg !404 ; line:81 col:23
  %.i184 = fsub fast float 1.000000e+00, %168, !dbg !404 ; line:81 col:23
  %.i286 = fsub fast float 1.000000e+00, %169, !dbg !404 ; line:81 col:23
  %175 = fmul fast float %173, %173, !dbg !405 ; line:81 col:34
  %176 = fmul fast float %175, %173, !dbg !406 ; line:81 col:38
  %177 = fmul fast float %176, %173, !dbg !407 ; line:81 col:42
  %178 = fmul fast float %177, %173, !dbg !408 ; line:81 col:46
  %.i087 = fmul fast float %.i082, %178, !dbg !409 ; line:81 col:29
  %.i188 = fmul fast float %.i184, %178, !dbg !409 ; line:81 col:29
  %.i289 = fmul fast float %.i286, %178, !dbg !409 ; line:81 col:29
  %.i090 = fadd fast float %167, %.i087, !dbg !410 ; line:81 col:15
  %.i191 = fadd fast float %168, %.i188, !dbg !410 ; line:81 col:15
  %.i292 = fadd fast float %169, %.i289, !dbg !410 ; line:81 col:15
  %179 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !411 ; line:81 col:5
  %180 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !412 ; line:91 col:12
  call void @llvm.dbg.value(metadata float %.i090, i64 0, metadata !311, metadata !204), !dbg !412 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i191, i64 0, metadata !311, metadata !211), !dbg !412 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i292, i64 0, metadata !311, metadata !212), !dbg !412 ; var:"fresnelFactor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i093 = fmul fast float %164, %.i090, !dbg !413 ; line:92 col:45
  %.i194 = fmul fast float %164, %.i191, !dbg !413 ; line:92 col:45
  %.i295 = fmul fast float %164, %.i292, !dbg !413 ; line:92 col:45
  %181 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !414 ; line:92 col:12
  call void @llvm.dbg.value(metadata float %.i093, i64 0, metadata !314, metadata !204), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i194, i64 0, metadata !314, metadata !211), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i295, i64 0, metadata !314, metadata !212), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %.i097 = fadd fast float %.i093, 1.000000e+00, !dbg !415 ; line:93 col:55
  %.i199 = fadd fast float %.i194, 1.000000e+00, !dbg !415 ; line:93 col:55
  %.i2101 = fadd fast float %.i295, 1.000000e+00, !dbg !415 ; line:93 col:55
  %.i0102 = fdiv fast float %.i093, %.i097, !dbg !416 ; line:93 col:37
  %.i1103 = fdiv fast float %.i194, %.i199, !dbg !416 ; line:93 col:37
  %.i2104 = fdiv fast float %.i295, %.i2101, !dbg !416 ; line:93 col:37
  %182 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !417 ; line:93 col:20
  call void @llvm.dbg.value(metadata float %.i0102, i64 0, metadata !314, metadata !204), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 0, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i1103, i64 0, metadata !314, metadata !211), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 32, 32) func:"BlinnPhong"
  call void @llvm.dbg.value(metadata float %.i2104, i64 0, metadata !314, metadata !212), !dbg !414 ; var:"specularAlbedo" !DIExpression(DW_OP_bit_piece, 64, 32) func:"BlinnPhong"
  %183 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gMaterial_cbuffer, i32 0), !dbg !418 ; line:95 col:13  ; CBufferLoadLegacy(handle,regIndex)
  %184 = extractvalue %dx.types.CBufRet.f32 %183, 0, !dbg !418 ; line:95 col:13
  %185 = extractvalue %dx.types.CBufRet.f32 %183, 1, !dbg !418 ; line:95 col:13
  %186 = extractvalue %dx.types.CBufRet.f32 %183, 2, !dbg !418 ; line:95 col:13
  %.i0105 = fadd fast float %184, %.i0102, !dbg !419 ; line:95 col:35
  %.i1106 = fadd fast float %185, %.i1103, !dbg !419 ; line:95 col:35
  %.i2107 = fadd fast float %186, %.i2104, !dbg !419 ; line:95 col:35
  %.i0108 = fmul fast float %.i0105, %.i072, !dbg !420 ; line:95 col:53
  %.i1109 = fmul fast float %.i1106, %.i173, !dbg !420 ; line:95 col:53
  %.i2110 = fmul fast float %.i2107, %.i274, !dbg !420 ; line:95 col:53
  %187 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !421 ; line:95 col:5
  br label %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", !dbg !422 ; line:118 col:5

"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit": ; preds = %120, %119
  %.0.i0 = phi float [ 0.000000e+00, %119 ], [ %.i0108, %120 ]
  %.0.i1 = phi float [ 0.000000e+00, %119 ], [ %.i1109, %120 ]
  %.0.i2 = phi float [ 0.000000e+00, %119 ], [ %.i2110, %120 ]
  %188 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !423 ; line:119 col:1
  %.i0111 = fadd fast float %color.0.i0, %.0.i0, !dbg !424 ; line:146 col:19
  %.i1112 = fadd fast float %color.0.i1, %.0.i1, !dbg !424 ; line:146 col:19
  %.i2113 = fadd fast float %color.0.i2, %.0.i2, !dbg !424 ; line:146 col:19
  %189 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !424 ; line:146 col:19
  call void @llvm.dbg.value(metadata float %.i0111, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i1112, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %.i2113, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %191, !dbg !425 ; line:147 col:13

; <label>:190                                     ; preds = %27
  br label %191, !dbg !426 ; line:149 col:13

; <label>:191                                     ; preds = %190, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit", %33
  %color.1.i0 = phi float [ %color.0.i0, %190 ], [ %.i0111, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i063, %33 ]
  %color.1.i1 = phi float [ %color.0.i1, %190 ], [ %.i1112, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i164, %33 ]
  %color.1.i2 = phi float [ %color.0.i2, %190 ], [ %.i2113, %"\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z.exit" ], [ %.i265, %33 ]
  call void @llvm.dbg.value(metadata float %color.1.i0, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.1.i1, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.1.i2, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  br label %192, !dbg !427 ; line:151 col:5

; <label>:192                                     ; preds = %191
  %193 = add nsw i32 %i.0, 1, !dbg !428 ; line:137 col:53
  %194 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !428 ; line:137 col:53
  call void @llvm.dbg.value(metadata i32 %193, i64 0, metadata !229, metadata !230), !dbg !228 ; var:"i" !DIExpression() func:"PS"
  %195 = call %dx.types.CBufRet.i32 @dx.op.cbufferLoadLegacy.i32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 92), !dbg !231 ; line:137 col:41  ; CBufferLoadLegacy(handle,regIndex)
  %196 = extractvalue %dx.types.CBufRet.i32 %195, 0, !dbg !231 ; line:137 col:41
  %197 = icmp slt i32 %193, %196, !dbg !232 ; line:137 col:23
  %198 = icmp ne i1 %197, false, !dbg !232 ; line:137 col:23
  %199 = icmp ne i1 %198, false, !dbg !233 ; line:137 col:5
  br i1 %199, label %27, label %._crit_edge, !dbg !233 ; line:137 col:5

._crit_edge:                                      ; preds = %192
  br label %200, !dbg !233 ; line:137 col:5

; <label>:200                                     ; preds = %._crit_edge, %0
  %color.2.i0 = phi float [ %color.1.i0, %._crit_edge ], [ %.i0, %0 ]
  %color.2.i1 = phi float [ %color.1.i1, %._crit_edge ], [ %.i1, %0 ]
  %color.2.i2 = phi float [ %color.1.i2, %._crit_edge ], [ %.i2, %0 ]
  call void @llvm.dbg.value(metadata float %color.2.i0, i64 0, metadata !220, metadata !204), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.2.i1, i64 0, metadata !220, metadata !211), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %color.2.i2, i64 0, metadata !220, metadata !212), !dbg !219 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %201 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !429 ; line:152 col:5
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %color.2.i0), !dbg !429 ; line:152 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %color.2.i1), !dbg !429 ; line:152 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %color.2.i2), !dbg !429 ; line:152 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float 1.000000e+00), !dbg !429 ; line:152 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  ret void, !dbg !429 ; line:152 col:5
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
!llvm.module.flags = !{!130, !131}
!llvm.ident = !{!132}
!dx.source.contents = !{!133}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!134}
!dx.source.args = !{!135}
!dx.version = !{!136}
!dx.valver = !{!137}
!dx.shaderModel = !{!138}
!dx.resources = !{!139}
!dx.typeAnnotations = !{!143, !179}
!dx.viewIdState = !{!182}
!dx.entryPoints = !{!183}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !16, globals: !71)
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
!16 = !{!17, !41, !59, !62, !65, !68}
!17 = !DISubprogram(name: "PS", scope: !1, file: !1, line: 132, type: !18, isLocal: false, isDefinition: true, scopeLine: 133, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @PS)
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
!41 = !DISubprogram(name: "ComputeDirectionalLight", linkageName: "\01?ComputeDirectionalLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@2@Z", scope: !1, file: !1, line: 98, type: !42, isLocal: false, isDefinition: true, scopeLine: 99, flags: DIFlagPrototyped, isOptimized: false)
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
!59 = !DISubprogram(name: "BlinnPhong", linkageName: "\01?BlinnPhong@@YA?AV?$vector@M$02@@V1@000UMaterial@@@Z", scope: !1, file: !1, line: 84, type: !60, isLocal: false, isDefinition: true, scopeLine: 85, flags: DIFlagPrototyped, isOptimized: false)
!60 = !DISubroutineType(types: !61)
!61 = !{!24, !24, !24, !24, !24, !54}
!62 = !DISubprogram(name: "SchlickFresnel", linkageName: "\01?SchlickFresnel@@YA?AV?$vector@M$02@@V1@00@Z", scope: !1, file: !1, line: 77, type: !63, isLocal: false, isDefinition: true, scopeLine: 78, flags: DIFlagPrototyped, isOptimized: false)
!63 = !DISubroutineType(types: !64)
!64 = !{!24, !24, !24, !24}
!65 = !DISubprogram(name: "ComputePointLight", linkageName: "\01?ComputePointLight@@YA?AV?$vector@M$02@@ULight@@UMaterial@@V1@22@Z", scope: !1, file: !1, line: 106, type: !66, isLocal: false, isDefinition: true, scopeLine: 107, flags: DIFlagPrototyped, isOptimized: false)
!66 = !DISubroutineType(types: !67)
!67 = !{!24, !44, !54, !24, !24, !24}
!68 = !DISubprogram(name: "CalculateAttenuation", linkageName: "\01?CalculateAttenuation@@YAMMMM@Z", scope: !1, file: !1, line: 72, type: !69, isLocal: false, isDefinition: true, scopeLine: 73, flags: DIFlagPrototyped, isOptimized: false)
!69 = !DISubroutineType(types: !70)
!70 = !{!8, !8, !8, !8}
!71 = !{!72, !101, !105}
!72 = !DIGlobalVariable(name: "gObjectConstants", linkageName: "\01?gObjectConstants@@3U?$ConstantBuffer@UObjectConstants@@@@A", scope: !0, file: !1, line: 68, type: !73, isLocal: false, isDefinition: true)
!73 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<ObjectConstants>", file: !1, line: 68, size: 32, align: 32, elements: !2, templateParams: !74)
!74 = !{!75}
!75 = !DITemplateTypeParameter(name: "T", type: !76)
!76 = !DICompositeType(tag: DW_TAG_structure_type, name: "ObjectConstants", file: !1, line: 20, size: 512, align: 32, elements: !77)
!77 = !{!78}
!78 = !DIDerivedType(tag: DW_TAG_member, name: "world", scope: !76, file: !1, line: 22, baseType: !79, size: 512, align: 32)
!79 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 68, baseType: !80)
!80 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 68, size: 512, align: 32, elements: !81, templateParams: !98)
!81 = !{!82, !83, !84, !85, !86, !87, !88, !89, !90, !91, !92, !93, !94, !95, !96, !97}
!82 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!83 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!84 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!85 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!86 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!87 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!88 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!89 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!90 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!91 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!92 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!93 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!94 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!95 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!96 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!97 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !80, file: !1, line: 68, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!98 = !{!13, !99, !100}
!99 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!100 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!101 = !DIGlobalVariable(name: "gMaterial", linkageName: "\01?gMaterial@@3U?$ConstantBuffer@UMaterial@@@@A", scope: !0, file: !1, line: 69, type: !102, isLocal: false, isDefinition: true)
!102 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<Material>", file: !1, line: 69, size: 32, align: 32, elements: !2, templateParams: !103)
!103 = !{!104}
!104 = !DITemplateTypeParameter(name: "T", type: !54)
!105 = !DIGlobalVariable(name: "gFrameConstants", linkageName: "\01?gFrameConstants@@3U?$ConstantBuffer@UFrameConstants@@@@A", scope: !0, file: !1, line: 70, type: !106, isLocal: false, isDefinition: true)
!106 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<FrameConstants>", file: !1, line: 70, size: 32, align: 32, elements: !2, templateParams: !107)
!107 = !{!108}
!108 = !DITemplateTypeParameter(name: "T", type: !109)
!109 = !DICompositeType(tag: DW_TAG_structure_type, name: "FrameConstants", file: !1, line: 32, size: 11808, align: 32, elements: !110)
!110 = !{!111, !112, !113, !114, !115, !116, !117, !118, !119, !120, !121, !122, !123, !124, !125, !129}
!111 = !DIDerivedType(tag: DW_TAG_member, name: "view", scope: !109, file: !1, line: 34, baseType: !79, size: 512, align: 32)
!112 = !DIDerivedType(tag: DW_TAG_member, name: "invView", scope: !109, file: !1, line: 35, baseType: !79, size: 512, align: 32, offset: 512)
!113 = !DIDerivedType(tag: DW_TAG_member, name: "proj", scope: !109, file: !1, line: 36, baseType: !79, size: 512, align: 32, offset: 1024)
!114 = !DIDerivedType(tag: DW_TAG_member, name: "invProj", scope: !109, file: !1, line: 37, baseType: !79, size: 512, align: 32, offset: 1536)
!115 = !DIDerivedType(tag: DW_TAG_member, name: "viewProj", scope: !109, file: !1, line: 38, baseType: !79, size: 512, align: 32, offset: 2048)
!116 = !DIDerivedType(tag: DW_TAG_member, name: "invViewProj", scope: !109, file: !1, line: 39, baseType: !79, size: 512, align: 32, offset: 2560)
!117 = !DIDerivedType(tag: DW_TAG_member, name: "viewPos", scope: !109, file: !1, line: 40, baseType: !4, size: 128, align: 32, offset: 3072)
!118 = !DIDerivedType(tag: DW_TAG_member, name: "renderTargetSize", scope: !109, file: !1, line: 41, baseType: !34, size: 64, align: 32, offset: 3200)
!119 = !DIDerivedType(tag: DW_TAG_member, name: "invRenderTargetSize", scope: !109, file: !1, line: 42, baseType: !34, size: 64, align: 32, offset: 3264)
!120 = !DIDerivedType(tag: DW_TAG_member, name: "nearZ", scope: !109, file: !1, line: 43, baseType: !8, size: 32, align: 32, offset: 3328)
!121 = !DIDerivedType(tag: DW_TAG_member, name: "farZ", scope: !109, file: !1, line: 44, baseType: !8, size: 32, align: 32, offset: 3360)
!122 = !DIDerivedType(tag: DW_TAG_member, name: "totalTime", scope: !109, file: !1, line: 45, baseType: !8, size: 32, align: 32, offset: 3392)
!123 = !DIDerivedType(tag: DW_TAG_member, name: "deltaTime", scope: !109, file: !1, line: 46, baseType: !8, size: 32, align: 32, offset: 3424)
!124 = !DIDerivedType(tag: DW_TAG_member, name: "ambientLight", scope: !109, file: !1, line: 47, baseType: !4, size: 128, align: 32, offset: 3456)
!125 = !DIDerivedType(tag: DW_TAG_member, name: "lights", scope: !109, file: !1, line: 48, baseType: !126, size: 8192, align: 32, offset: 3584)
!126 = !DICompositeType(tag: DW_TAG_array_type, baseType: !44, size: 8192, align: 32, elements: !127)
!127 = !{!128}
!128 = !DISubrange(count: 16)
!129 = !DIDerivedType(tag: DW_TAG_member, name: "numLights", scope: !109, file: !1, line: 49, baseType: !15, size: 32, align: 32, offset: 11776)
!130 = !{i32 2, !"Dwarf Version", i32 4}
!131 = !{i32 2, !"Debug Info Version", i32 3}
!132 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!133 = !{!"Assets\5CShaders\5CBasic.hlsl", !"#pragma pack_matrix(row_major)\0D\0A\0D\0A#define MAX_LIGHTS 16\0D\0A\0D\0A#define LIGHT_TYPE_DIRECTIONAL 0\0D\0A#define LIGHT_TYPE_POINT 1\0D\0A\0D\0Astruct Light\0D\0A{\0D\0A    int type;\0D\0A    float3 pad;\0D\0A    float3 strength;\0D\0A    float falloffStart;\0D\0A    float3 direction;\0D\0A    float falloffEnd;\0D\0A    float3 position;\0D\0A    float spotlightPower;\0D\0A};\0D\0A\0D\0Astruct ObjectConstants\0D\0A{\0D\0A    float4x4 world;\0D\0A};\0D\0A\0D\0Astruct Material\0D\0A{\0D\0A    float4 diffuseAlbedo;\0D\0A    float3 fresnelR0;\0D\0A    float roughness;\0D\0A};\0D\0A\0D\0Astruct FrameConstants\0D\0A{\0D\0A    float4x4 view;\0D\0A    float4x4 invView;\0D\0A    float4x4 proj;\0D\0A    float4x4 invProj;\0D\0A    float4x4 viewProj;\0D\0A    float4x4 invViewProj;\0D\0A    float4 viewPos;\0D\0A    float2 renderTargetSize;\0D\0A    float2 invRenderTargetSize;\0D\0A    float nearZ;\0D\0A    float farZ;\0D\0A    float totalTime;\0D\0A    float deltaTime;\0D\0A    float4 ambientLight;\0D\0A    Light lights[MAX_LIGHTS];\0D\0A    int numLights;\0D\0A};\0D\0A\0D\0A\0D\0Astruct VertexIn\0D\0A{\0D\0A    float3 pos : POSITION;\0D\0A    float3 normal : NORMAL;\0D\0A    float2 uv : UV;\0D\0A};\0D\0A\0D\0Astruct VertexOut\0D\0A{\0D\0A    float4 posH : SV_POSITION;\0D\0A    float3 posWorld : TEXCOORD0;\0D\0A    float3 normal : TEXCOORD1;\0D\0A    float2 uv : TEXCOORD2;\0D\0A};\0D\0A\0D\0AConstantBuffer<ObjectConstants> gObjectConstants : register(b0);\0D\0AConstantBuffer<Material> gMaterial : register(b1);\0D\0AConstantBuffer<FrameConstants> gFrameConstants : register(b2);\0D\0A\0D\0Afloat CalculateAttenuation(float distance, float falloffStart, float falloffEnd)\0D\0A{\0D\0A    return saturate((falloffEnd - distance) / (falloffEnd - falloffStart));\0D\0A}\0D\0A\0D\0Afloat3 SchlickFresnel(float3 r0, float3 normal, float3 lightDir)\0D\0A{\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float t = 1.0f - cosTheta;\0D\0A    return r0 + (1.0f - r0) * (t * t * t * t * t);\0D\0A}\0D\0A\0D\0Afloat3 BlinnPhong(float3 lightStrength, float3 lightDir, float3 normal, float3 toEye, Material mat)\0D\0A{\0D\0A    const float m = (1.0f - mat.roughness) * 256.0f;\0D\0A    float3 halfVec = normalize(toEye + lightDir);\0D\0A    float cosH = saturate(dot(normal, halfVec));\0D\0A\0D\0A    float roughnessFactor = (m + 8.0f) / 8.0f * pow(cosH, m);\0D\0A    float3 fresnelFactor = SchlickFresnel(mat.fresnelR0, normal, lightDir);\0D\0A    float3 specularAlbedo = roughnessFactor * fresnelFactor;\0D\0A    specularAlbedo = specularAlbedo / (specularAlbedo + 1.0f);\0D\0A\0D\0A    return (mat.diffuseAlbedo.rgb + specularAlbedo) * lightStrength;\0D\0A}\0D\0A\0D\0Afloat3 ComputeDirectionalLight(Light light, Material material, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightDir = -light.direction;\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0Afloat3 ComputePointLight(Light light, Material material, float3 pos, float3 normal, float3 toEye)\0D\0A{\0D\0A    float3 lightVec = light.position - pos;\0D\0A    float distance = length(lightVec);\0D\0A\0D\0A    if (distance > light.falloffEnd)\0D\0A        return 0.0f;\0D\0A\0D\0A    float attenuation = CalculateAttenuation(distance, light.falloffStart, light.falloffEnd);\0D\0A    float3 lightDir = normalize(lightVec);\0D\0A    float cosTheta = saturate(dot(normal, lightDir));\0D\0A    float3 lightStrength = cosTheta * attenuation * light.strength;\0D\0A    return BlinnPhong(lightStrength, lightDir, normal, toEye, material);\0D\0A}\0D\0A\0D\0AVertexOut VS(VertexIn vin)\0D\0A{\0D\0A    VertexOut vout;\0D\0A    float4 posWorld = mul(float4(vin.pos, 1.0f), gObjectConstants.world);\0D\0A    vout.posH = mul(posWorld, gFrameConstants.viewProj);\0D\0A    vout.posWorld = posWorld.xyz;\0D\0A    vout.normal = mul(vin.normal, (float3x3) gObjectConstants.world);\0D\0A    vout.uv = vin.uv;\0D\0A    return vout;\0D\0A}\0D\0A\0D\0Afloat4 PS(VertexOut vout) : SV_TARGET\0D\0A{\0D\0A    float3 color = gFrameConstants.ambientLight.xyz * gMaterial.diffuseAlbedo.xyz;\0D\0A    float3 normal = normalize(vout.normal);\0D\0A    float3 toEye = gFrameConstants.viewPos.xyz - vout.posWorld;\0D\0A    for (int i = 0; i < gFrameConstants.numLights; i++)\0D\0A    {\0D\0A        Light light = gFrameConstants.lights[i];\0D\0A        switch (gFrameConstants.lights[i].type) \0D\0A        {\0D\0A        case LIGHT_TYPE_DIRECTIONAL:\0D\0A            color += ComputeDirectionalLight(light, gMaterial, normal, toEye);\0D\0A            break;\0D\0A        case LIGHT_TYPE_POINT:\0D\0A            color += ComputePointLight(light, gMaterial, vout.posWorld, normal, toEye);\0D\0A            break;\0D\0A        default:\0D\0A            break;\0D\0A        }\0D\0A    }\0D\0A    return float4(color, 1.0f);\0D\0A   //  return float4(0.0f, vout.uv.y, 0.0f, 1.0f);\0D\0A}\0D\0A"}
!134 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!135 = !{!"-E", !"PS", !"-T", !"ps_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_ps.cso", !"-Qembed_debug"}
!136 = !{i32 1, i32 0}
!137 = !{i32 1, i32 8}
!138 = !{!"ps", i32 6, i32 0}
!139 = !{null, null, !140, null}
!140 = !{!141, !142}
!141 = !{i32 0, %gMaterial* undef, !"gMaterial", i32 0, i32 1, i32 1, i32 32, null}
!142 = !{i32 1, %hostlayout.gFrameConstants* undef, !"gFrameConstants", i32 0, i32 2, i32 1, i32 1476, null}
!143 = !{i32 0, %struct.Material undef, !144, %struct.Light undef, !148, %gMaterial undef, !157, %hostlayout.struct.FrameConstants undef, !159, %hostlayout.gFrameConstants undef, !177}
!144 = !{i32 32, !145, !146, !147}
!145 = !{i32 6, !"diffuseAlbedo", i32 3, i32 0, i32 7, i32 9}
!146 = !{i32 6, !"fresnelR0", i32 3, i32 16, i32 7, i32 9}
!147 = !{i32 6, !"roughness", i32 3, i32 28, i32 7, i32 9}
!148 = !{i32 64, !149, !150, !151, !152, !153, !154, !155, !156}
!149 = !{i32 6, !"type", i32 3, i32 0, i32 7, i32 4}
!150 = !{i32 6, !"pad", i32 3, i32 4, i32 7, i32 9}
!151 = !{i32 6, !"strength", i32 3, i32 16, i32 7, i32 9}
!152 = !{i32 6, !"falloffStart", i32 3, i32 28, i32 7, i32 9}
!153 = !{i32 6, !"direction", i32 3, i32 32, i32 7, i32 9}
!154 = !{i32 6, !"falloffEnd", i32 3, i32 44, i32 7, i32 9}
!155 = !{i32 6, !"position", i32 3, i32 48, i32 7, i32 9}
!156 = !{i32 6, !"spotlightPower", i32 3, i32 60, i32 7, i32 9}
!157 = !{i32 32, !158}
!158 = !{i32 6, !"gMaterial", i32 3, i32 0}
!159 = !{i32 1476, !160, !162, !163, !164, !165, !166, !167, !168, !169, !170, !171, !172, !173, !174, !175, !176}
!160 = !{i32 6, !"view", i32 2, !161, i32 3, i32 0, i32 7, i32 9}
!161 = !{i32 4, i32 4, i32 1}
!162 = !{i32 6, !"invView", i32 2, !161, i32 3, i32 64, i32 7, i32 9}
!163 = !{i32 6, !"proj", i32 2, !161, i32 3, i32 128, i32 7, i32 9}
!164 = !{i32 6, !"invProj", i32 2, !161, i32 3, i32 192, i32 7, i32 9}
!165 = !{i32 6, !"viewProj", i32 2, !161, i32 3, i32 256, i32 7, i32 9}
!166 = !{i32 6, !"invViewProj", i32 2, !161, i32 3, i32 320, i32 7, i32 9}
!167 = !{i32 6, !"viewPos", i32 3, i32 384, i32 7, i32 9}
!168 = !{i32 6, !"renderTargetSize", i32 3, i32 400, i32 7, i32 9}
!169 = !{i32 6, !"invRenderTargetSize", i32 3, i32 408, i32 7, i32 9}
!170 = !{i32 6, !"nearZ", i32 3, i32 416, i32 7, i32 9}
!171 = !{i32 6, !"farZ", i32 3, i32 420, i32 7, i32 9}
!172 = !{i32 6, !"totalTime", i32 3, i32 424, i32 7, i32 9}
!173 = !{i32 6, !"deltaTime", i32 3, i32 428, i32 7, i32 9}
!174 = !{i32 6, !"ambientLight", i32 3, i32 432, i32 7, i32 9}
!175 = !{i32 6, !"lights", i32 3, i32 448}
!176 = !{i32 6, !"numLights", i32 3, i32 1472, i32 7, i32 4}
!177 = !{i32 1476, !178}
!178 = !{i32 6, !"gFrameConstants", i32 3, i32 0}
!179 = !{i32 1, void ()* @PS, !180}
!180 = !{!181}
!181 = !{i32 0, !2, !2}
!182 = !{[16 x i32] [i32 14, i32 4, i32 0, i32 0, i32 0, i32 0, i32 7, i32 7, i32 7, i32 0, i32 7, i32 7, i32 7, i32 0, i32 0, i32 0]}
!183 = !{void ()* @PS, !"PS", !184, !139, !197}
!184 = !{!185, !194, null}
!185 = !{!186, !188, !190, !192}
!186 = !{i32 0, !"SV_Position", i8 9, i8 3, !187, i8 4, i32 1, i8 4, i32 0, i8 0, null}
!187 = !{i32 0}
!188 = !{i32 1, !"TEXCOORD", i8 9, i8 0, !187, i8 2, i32 1, i8 3, i32 1, i8 0, !189}
!189 = !{i32 3, i32 7}
!190 = !{i32 2, !"TEXCOORD", i8 9, i8 0, !191, i8 2, i32 1, i8 3, i32 2, i8 0, !189}
!191 = !{i32 1}
!192 = !{i32 3, !"TEXCOORD", i8 9, i8 0, !193, i8 2, i32 1, i8 2, i32 3, i8 0, null}
!193 = !{i32 2}
!194 = !{!195}
!195 = !{i32 0, !"SV_Target", i8 9, i8 16, !187, i8 0, i32 1, i8 4, i32 0, i8 0, !196}
!196 = !{i32 3, i32 15}
!197 = !{i32 0, i64 1}
!198 = !DILocation(line: 132, column: 21, scope: !17)
!199 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "vout", arg: 1, scope: !17, file: !1, line: 132, type: !20)
!200 = !DIExpression(DW_OP_bit_piece, 224, 32)
!201 = !DIExpression(DW_OP_bit_piece, 256, 32)
!202 = !DIExpression(DW_OP_bit_piece, 288, 32)
!203 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "pos", arg: 3, scope: !65, file: !1, line: 106, type: !24)
!204 = !DIExpression(DW_OP_bit_piece, 0, 32)
!205 = !DILocation(line: 106, column: 65, scope: !65, inlinedAt: !206)
!206 = distinct !DILocation(line: 146, column: 22, scope: !207)
!207 = distinct !DILexicalBlock(scope: !208, file: !1, line: 141, column: 9)
!208 = distinct !DILexicalBlock(scope: !209, file: !1, line: 138, column: 5)
!209 = distinct !DILexicalBlock(scope: !210, file: !1, line: 137, column: 5)
!210 = distinct !DILexicalBlock(scope: !17, file: !1, line: 137, column: 5)
!211 = !DIExpression(DW_OP_bit_piece, 32, 32)
!212 = !DIExpression(DW_OP_bit_piece, 64, 32)
!213 = !DIExpression(DW_OP_bit_piece, 128, 32)
!214 = !DIExpression(DW_OP_bit_piece, 160, 32)
!215 = !DIExpression(DW_OP_bit_piece, 192, 32)
!216 = !DILocation(line: 134, column: 20, scope: !17)
!217 = !DILocation(line: 134, column: 55, scope: !17)
!218 = !DILocation(line: 134, column: 53, scope: !17)
!219 = !DILocation(line: 134, column: 12, scope: !17)
!220 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "color", scope: !17, file: !1, line: 134, type: !24)
!221 = !DILocation(line: 135, column: 21, scope: !17)
!222 = !DILocation(line: 135, column: 12, scope: !17)
!223 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "normal", scope: !17, file: !1, line: 135, type: !24)
!224 = !DILocation(line: 136, column: 20, scope: !17)
!225 = !DILocation(line: 136, column: 48, scope: !17)
!226 = !DILocation(line: 136, column: 12, scope: !17)
!227 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "toEye", scope: !17, file: !1, line: 136, type: !24)
!228 = !DILocation(line: 137, column: 14, scope: !210)
!229 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "i", scope: !210, file: !1, line: 137, type: !15)
!230 = !DIExpression()
!231 = !DILocation(line: 137, column: 41, scope: !209)
!232 = !DILocation(line: 137, column: 23, scope: !209)
!233 = !DILocation(line: 137, column: 5, scope: !210)
!234 = !DILocation(line: 139, column: 23, scope: !208)
!235 = !DILocation(line: 140, column: 43, scope: !208)
!236 = !DILocation(line: 140, column: 9, scope: !208)
!237 = !DILocation(line: 143, column: 53, scope: !207)
!238 = !DILocation(line: 143, column: 22, scope: !207)
!239 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 4, scope: !41, file: !1, line: 98, type: !24)
!240 = !DILocation(line: 98, column: 86, scope: !41, inlinedAt: !241)
!241 = distinct !DILocation(line: 143, column: 22, scope: !207)
!242 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 3, scope: !41, file: !1, line: 98, type: !24)
!243 = !DILocation(line: 98, column: 71, scope: !41, inlinedAt: !241)
!244 = !DILocation(line: 100, column: 30, scope: !41, inlinedAt: !241)
!245 = !DILocation(line: 100, column: 23, scope: !41, inlinedAt: !241)
!246 = !DILocation(line: 100, column: 12, scope: !41, inlinedAt: !241)
!247 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightDir", scope: !41, file: !1, line: 100, type: !24)
!248 = !DILocation(line: 101, column: 31, scope: !41, inlinedAt: !241)
!249 = !DILocation(line: 101, column: 22, scope: !41, inlinedAt: !241)
!250 = !DILocation(line: 101, column: 11, scope: !41, inlinedAt: !241)
!251 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !41, file: !1, line: 101, type: !8)
!252 = !DILocation(line: 102, column: 45, scope: !41, inlinedAt: !241)
!253 = !DILocation(line: 102, column: 37, scope: !41, inlinedAt: !241)
!254 = !DILocation(line: 102, column: 12, scope: !41, inlinedAt: !241)
!255 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightStrength", scope: !41, file: !1, line: 102, type: !24)
!256 = !DILocation(line: 103, column: 12, scope: !41, inlinedAt: !241)
!257 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 4, scope: !59, file: !1, line: 84, type: !24)
!258 = !DILocation(line: 84, column: 80, scope: !59, inlinedAt: !259)
!259 = distinct !DILocation(line: 103, column: 12, scope: !41, inlinedAt: !241)
!260 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 3, scope: !59, file: !1, line: 84, type: !24)
!261 = !DILocation(line: 84, column: 65, scope: !59, inlinedAt: !259)
!262 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightDir", arg: 2, scope: !59, file: !1, line: 84, type: !24)
!263 = !DILocation(line: 84, column: 48, scope: !59, inlinedAt: !259)
!264 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightStrength", arg: 1, scope: !59, file: !1, line: 84, type: !24)
!265 = !DILocation(line: 84, column: 26, scope: !59, inlinedAt: !259)
!266 = !DILocation(line: 86, column: 33, scope: !59, inlinedAt: !259)
!267 = !DILocation(line: 86, column: 27, scope: !59, inlinedAt: !259)
!268 = !DILocation(line: 86, column: 44, scope: !59, inlinedAt: !259)
!269 = !DILocation(line: 86, column: 17, scope: !59, inlinedAt: !259)
!270 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "m", scope: !59, file: !1, line: 86, type: !271)
!271 = !DIDerivedType(tag: DW_TAG_const_type, baseType: !8)
!272 = !DILocation(line: 87, column: 38, scope: !59, inlinedAt: !259)
!273 = !DILocation(line: 87, column: 22, scope: !59, inlinedAt: !259)
!274 = !DILocation(line: 87, column: 12, scope: !59, inlinedAt: !259)
!275 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "halfVec", scope: !59, file: !1, line: 87, type: !24)
!276 = !DILocation(line: 88, column: 27, scope: !59, inlinedAt: !259)
!277 = !DILocation(line: 88, column: 18, scope: !59, inlinedAt: !259)
!278 = !DILocation(line: 88, column: 11, scope: !59, inlinedAt: !259)
!279 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosH", scope: !59, file: !1, line: 88, type: !8)
!280 = !DILocation(line: 90, column: 32, scope: !59, inlinedAt: !259)
!281 = !DILocation(line: 90, column: 40, scope: !59, inlinedAt: !259)
!282 = !DILocation(line: 90, column: 49, scope: !59, inlinedAt: !259)
!283 = !DILocation(line: 90, column: 47, scope: !59, inlinedAt: !259)
!284 = !DILocation(line: 90, column: 11, scope: !59, inlinedAt: !259)
!285 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "roughnessFactor", scope: !59, file: !1, line: 90, type: !8)
!286 = !DILocation(line: 91, column: 47, scope: !59, inlinedAt: !259)
!287 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "r0", arg: 1, scope: !62, file: !1, line: 77, type: !24)
!288 = !DILocation(line: 77, column: 30, scope: !62, inlinedAt: !289)
!289 = distinct !DILocation(line: 91, column: 28, scope: !59, inlinedAt: !259)
!290 = !DILocation(line: 91, column: 28, scope: !59, inlinedAt: !259)
!291 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "lightDir", arg: 3, scope: !62, file: !1, line: 77, type: !24)
!292 = !DILocation(line: 77, column: 56, scope: !62, inlinedAt: !289)
!293 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 2, scope: !62, file: !1, line: 77, type: !24)
!294 = !DILocation(line: 77, column: 41, scope: !62, inlinedAt: !289)
!295 = !DILocation(line: 79, column: 31, scope: !62, inlinedAt: !289)
!296 = !DILocation(line: 79, column: 22, scope: !62, inlinedAt: !289)
!297 = !DILocation(line: 79, column: 11, scope: !62, inlinedAt: !289)
!298 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !62, file: !1, line: 79, type: !8)
!299 = !DILocation(line: 80, column: 20, scope: !62, inlinedAt: !289)
!300 = !DILocation(line: 80, column: 11, scope: !62, inlinedAt: !289)
!301 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "t", scope: !62, file: !1, line: 80, type: !8)
!302 = !DILocation(line: 81, column: 23, scope: !62, inlinedAt: !289)
!303 = !DILocation(line: 81, column: 34, scope: !62, inlinedAt: !289)
!304 = !DILocation(line: 81, column: 38, scope: !62, inlinedAt: !289)
!305 = !DILocation(line: 81, column: 42, scope: !62, inlinedAt: !289)
!306 = !DILocation(line: 81, column: 46, scope: !62, inlinedAt: !289)
!307 = !DILocation(line: 81, column: 29, scope: !62, inlinedAt: !289)
!308 = !DILocation(line: 81, column: 15, scope: !62, inlinedAt: !289)
!309 = !DILocation(line: 81, column: 5, scope: !62, inlinedAt: !289)
!310 = !DILocation(line: 91, column: 12, scope: !59, inlinedAt: !259)
!311 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "fresnelFactor", scope: !59, file: !1, line: 91, type: !24)
!312 = !DILocation(line: 92, column: 45, scope: !59, inlinedAt: !259)
!313 = !DILocation(line: 92, column: 12, scope: !59, inlinedAt: !259)
!314 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "specularAlbedo", scope: !59, file: !1, line: 92, type: !24)
!315 = !DILocation(line: 93, column: 55, scope: !59, inlinedAt: !259)
!316 = !DILocation(line: 93, column: 37, scope: !59, inlinedAt: !259)
!317 = !DILocation(line: 93, column: 20, scope: !59, inlinedAt: !259)
!318 = !DILocation(line: 95, column: 13, scope: !59, inlinedAt: !259)
!319 = !DILocation(line: 95, column: 35, scope: !59, inlinedAt: !259)
!320 = !DILocation(line: 95, column: 53, scope: !59, inlinedAt: !259)
!321 = !DILocation(line: 95, column: 5, scope: !59, inlinedAt: !259)
!322 = !DILocation(line: 103, column: 5, scope: !41, inlinedAt: !241)
!323 = !DILocation(line: 143, column: 19, scope: !207)
!324 = !DILocation(line: 144, column: 13, scope: !207)
!325 = !DILocation(line: 146, column: 47, scope: !207)
!326 = !DILocation(line: 146, column: 22, scope: !207)
!327 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "toEye", arg: 5, scope: !65, file: !1, line: 106, type: !24)
!328 = !DILocation(line: 106, column: 92, scope: !65, inlinedAt: !206)
!329 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "normal", arg: 4, scope: !65, file: !1, line: 106, type: !24)
!330 = !DILocation(line: 106, column: 77, scope: !65, inlinedAt: !206)
!331 = !DILocation(line: 108, column: 29, scope: !65, inlinedAt: !206)
!332 = !DILocation(line: 108, column: 38, scope: !65, inlinedAt: !206)
!333 = !DILocation(line: 108, column: 12, scope: !65, inlinedAt: !206)
!334 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightVec", scope: !65, file: !1, line: 108, type: !24)
!335 = !DILocation(line: 109, column: 22, scope: !65, inlinedAt: !206)
!336 = !DILocation(line: 109, column: 11, scope: !65, inlinedAt: !206)
!337 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "distance", scope: !65, file: !1, line: 109, type: !8)
!338 = !DILocation(line: 111, column: 26, scope: !339, inlinedAt: !206)
!339 = distinct !DILexicalBlock(scope: !65, file: !1, line: 111, column: 9)
!340 = !DILocation(line: 111, column: 18, scope: !339, inlinedAt: !206)
!341 = !DILocation(line: 111, column: 9, scope: !65, inlinedAt: !206)
!342 = !DILocation(line: 112, column: 9, scope: !339, inlinedAt: !206)
!343 = !DILocation(line: 114, column: 82, scope: !65, inlinedAt: !206)
!344 = !DILocation(line: 114, column: 62, scope: !65, inlinedAt: !206)
!345 = !DILocation(line: 114, column: 25, scope: !65, inlinedAt: !206)
!346 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "falloffEnd", arg: 3, scope: !68, file: !1, line: 72, type: !8)
!347 = !DILocation(line: 72, column: 70, scope: !68, inlinedAt: !348)
!348 = distinct !DILocation(line: 114, column: 25, scope: !65, inlinedAt: !206)
!349 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "falloffStart", arg: 2, scope: !68, file: !1, line: 72, type: !8)
!350 = !DILocation(line: 72, column: 50, scope: !68, inlinedAt: !348)
!351 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "distance", arg: 1, scope: !68, file: !1, line: 72, type: !8)
!352 = !DILocation(line: 72, column: 34, scope: !68, inlinedAt: !348)
!353 = !DILocation(line: 74, column: 33, scope: !68, inlinedAt: !348)
!354 = !DILocation(line: 74, column: 59, scope: !68, inlinedAt: !348)
!355 = !DILocation(line: 74, column: 45, scope: !68, inlinedAt: !348)
!356 = !DILocation(line: 74, column: 12, scope: !68, inlinedAt: !348)
!357 = !DILocation(line: 74, column: 5, scope: !68, inlinedAt: !348)
!358 = !DILocation(line: 114, column: 11, scope: !65, inlinedAt: !206)
!359 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "attenuation", scope: !65, file: !1, line: 114, type: !8)
!360 = !DILocation(line: 115, column: 23, scope: !65, inlinedAt: !206)
!361 = !DILocation(line: 115, column: 12, scope: !65, inlinedAt: !206)
!362 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightDir", scope: !65, file: !1, line: 115, type: !24)
!363 = !DILocation(line: 116, column: 31, scope: !65, inlinedAt: !206)
!364 = !DILocation(line: 116, column: 22, scope: !65, inlinedAt: !206)
!365 = !DILocation(line: 116, column: 11, scope: !65, inlinedAt: !206)
!366 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "cosTheta", scope: !65, file: !1, line: 116, type: !8)
!367 = !DILocation(line: 117, column: 37, scope: !65, inlinedAt: !206)
!368 = !DILocation(line: 117, column: 59, scope: !65, inlinedAt: !206)
!369 = !DILocation(line: 117, column: 51, scope: !65, inlinedAt: !206)
!370 = !DILocation(line: 117, column: 12, scope: !65, inlinedAt: !206)
!371 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "lightStrength", scope: !65, file: !1, line: 117, type: !24)
!372 = !DILocation(line: 118, column: 12, scope: !65, inlinedAt: !206)
!373 = !DILocation(line: 84, column: 80, scope: !59, inlinedAt: !374)
!374 = distinct !DILocation(line: 118, column: 12, scope: !65, inlinedAt: !206)
!375 = !DILocation(line: 84, column: 65, scope: !59, inlinedAt: !374)
!376 = !DILocation(line: 84, column: 48, scope: !59, inlinedAt: !374)
!377 = !DILocation(line: 84, column: 26, scope: !59, inlinedAt: !374)
!378 = !DILocation(line: 86, column: 33, scope: !59, inlinedAt: !374)
!379 = !DILocation(line: 86, column: 27, scope: !59, inlinedAt: !374)
!380 = !DILocation(line: 86, column: 44, scope: !59, inlinedAt: !374)
!381 = !DILocation(line: 86, column: 17, scope: !59, inlinedAt: !374)
!382 = !DILocation(line: 87, column: 38, scope: !59, inlinedAt: !374)
!383 = !DILocation(line: 87, column: 22, scope: !59, inlinedAt: !374)
!384 = !DILocation(line: 87, column: 12, scope: !59, inlinedAt: !374)
!385 = !DILocation(line: 88, column: 27, scope: !59, inlinedAt: !374)
!386 = !DILocation(line: 88, column: 18, scope: !59, inlinedAt: !374)
!387 = !DILocation(line: 88, column: 11, scope: !59, inlinedAt: !374)
!388 = !DILocation(line: 90, column: 32, scope: !59, inlinedAt: !374)
!389 = !DILocation(line: 90, column: 40, scope: !59, inlinedAt: !374)
!390 = !DILocation(line: 90, column: 49, scope: !59, inlinedAt: !374)
!391 = !DILocation(line: 90, column: 47, scope: !59, inlinedAt: !374)
!392 = !DILocation(line: 90, column: 11, scope: !59, inlinedAt: !374)
!393 = !DILocation(line: 91, column: 47, scope: !59, inlinedAt: !374)
!394 = !DILocation(line: 77, column: 30, scope: !62, inlinedAt: !395)
!395 = distinct !DILocation(line: 91, column: 28, scope: !59, inlinedAt: !374)
!396 = !DILocation(line: 91, column: 28, scope: !59, inlinedAt: !374)
!397 = !DILocation(line: 77, column: 56, scope: !62, inlinedAt: !395)
!398 = !DILocation(line: 77, column: 41, scope: !62, inlinedAt: !395)
!399 = !DILocation(line: 79, column: 31, scope: !62, inlinedAt: !395)
!400 = !DILocation(line: 79, column: 22, scope: !62, inlinedAt: !395)
!401 = !DILocation(line: 79, column: 11, scope: !62, inlinedAt: !395)
!402 = !DILocation(line: 80, column: 20, scope: !62, inlinedAt: !395)
!403 = !DILocation(line: 80, column: 11, scope: !62, inlinedAt: !395)
!404 = !DILocation(line: 81, column: 23, scope: !62, inlinedAt: !395)
!405 = !DILocation(line: 81, column: 34, scope: !62, inlinedAt: !395)
!406 = !DILocation(line: 81, column: 38, scope: !62, inlinedAt: !395)
!407 = !DILocation(line: 81, column: 42, scope: !62, inlinedAt: !395)
!408 = !DILocation(line: 81, column: 46, scope: !62, inlinedAt: !395)
!409 = !DILocation(line: 81, column: 29, scope: !62, inlinedAt: !395)
!410 = !DILocation(line: 81, column: 15, scope: !62, inlinedAt: !395)
!411 = !DILocation(line: 81, column: 5, scope: !62, inlinedAt: !395)
!412 = !DILocation(line: 91, column: 12, scope: !59, inlinedAt: !374)
!413 = !DILocation(line: 92, column: 45, scope: !59, inlinedAt: !374)
!414 = !DILocation(line: 92, column: 12, scope: !59, inlinedAt: !374)
!415 = !DILocation(line: 93, column: 55, scope: !59, inlinedAt: !374)
!416 = !DILocation(line: 93, column: 37, scope: !59, inlinedAt: !374)
!417 = !DILocation(line: 93, column: 20, scope: !59, inlinedAt: !374)
!418 = !DILocation(line: 95, column: 13, scope: !59, inlinedAt: !374)
!419 = !DILocation(line: 95, column: 35, scope: !59, inlinedAt: !374)
!420 = !DILocation(line: 95, column: 53, scope: !59, inlinedAt: !374)
!421 = !DILocation(line: 95, column: 5, scope: !59, inlinedAt: !374)
!422 = !DILocation(line: 118, column: 5, scope: !65, inlinedAt: !206)
!423 = !DILocation(line: 119, column: 1, scope: !65, inlinedAt: !206)
!424 = !DILocation(line: 146, column: 19, scope: !207)
!425 = !DILocation(line: 147, column: 13, scope: !207)
!426 = !DILocation(line: 149, column: 13, scope: !207)
!427 = !DILocation(line: 151, column: 5, scope: !208)
!428 = !DILocation(line: 137, column: 53, scope: !209)
!429 = !DILocation(line: 152, column: 5, scope: !17)
