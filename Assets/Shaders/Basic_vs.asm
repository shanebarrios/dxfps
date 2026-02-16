;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; POSITION                 0   xyz         0     NONE   float   xyz 
; NORMAL                   0   xyz         1     NONE   float   xyz 
; UV                       0   xy          2     NONE   float       
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float   xyzw
; TEXCOORD                 0   xyz         1     NONE   float   xyz 
;
; shader debug name: 2995dabd25954ac3417ec727dbf276f6.pdb
; shader hash: 2995dabd25954ac3417ec727dbf276f6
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
; SigOutputElements: 2
; SigPatchConstOrPrimElements: 0
; SigInputVectors: 3
; SigOutputVectors[0]: 2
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
;
; Buffer Definitions:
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
;       
;       } gFrameConstants;                            ; Offset:    0
;
;   
;   } gFrameConstants;                                ; Offset:    0 Size:   432
;
; }
;
;
; Resource Bindings:
;
; Name                                 Type  Format         Dim      ID      HLSL Bind  Count
; ------------------------------ ---------- ------- ----------- ------- -------------- ------
; gFrameConstants                   cbuffer      NA          NA     CB0            cb1     1
;
;
; ViewId state:
;
; Number of inputs: 10, outputs: 7
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 0, 1, 2 }
;   output 1 depends on inputs: { 0, 1, 2 }
;   output 2 depends on inputs: { 0, 1, 2 }
;   output 3 depends on inputs: { 0, 1, 2 }
;   output 4 depends on inputs: { 4 }
;   output 5 depends on inputs: { 5 }
;   output 6 depends on inputs: { 6 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

%dx.types.Handle = type { i8* }
%dx.types.CBufRet.f32 = type { float, float, float, float }
%hostlayout.gFrameConstants = type { %hostlayout.struct.FrameConstants }
%hostlayout.struct.FrameConstants = type { [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], [4 x <4 x float>], <4 x float>, <2 x float>, <2 x float>, float, float, float, float }

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

define void @VS() {
  %gFrameConstants_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 0, i32 1, i1 false), !dbg !140 ; line:41 col:23  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !141, metadata !142), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !141, metadata !144), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !141, metadata !145), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"VS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 0, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !146, metadata !147), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  %5 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 1, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !146, metadata !148), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  %6 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 2, i32 undef), !dbg !140 ; line:41 col:23  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !146, metadata !149), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !146, metadata !142), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !146, metadata !144), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !146, metadata !147), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !146, metadata !148), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !146, metadata !150), !dbg !140 ; var:"vin" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  %7 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 16), !dbg !151 ; line:44 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %8 = extractvalue %dx.types.CBufRet.f32 %7, 0, !dbg !151 ; line:44 col:59
  %9 = extractvalue %dx.types.CBufRet.f32 %7, 1, !dbg !151 ; line:44 col:59
  %10 = extractvalue %dx.types.CBufRet.f32 %7, 2, !dbg !151 ; line:44 col:59
  %11 = extractvalue %dx.types.CBufRet.f32 %7, 3, !dbg !151 ; line:44 col:59
  %12 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 17), !dbg !151 ; line:44 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %13 = extractvalue %dx.types.CBufRet.f32 %12, 0, !dbg !151 ; line:44 col:59
  %14 = extractvalue %dx.types.CBufRet.f32 %12, 1, !dbg !151 ; line:44 col:59
  %15 = extractvalue %dx.types.CBufRet.f32 %12, 2, !dbg !151 ; line:44 col:59
  %16 = extractvalue %dx.types.CBufRet.f32 %12, 3, !dbg !151 ; line:44 col:59
  %17 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 18), !dbg !151 ; line:44 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %18 = extractvalue %dx.types.CBufRet.f32 %17, 0, !dbg !151 ; line:44 col:59
  %19 = extractvalue %dx.types.CBufRet.f32 %17, 1, !dbg !151 ; line:44 col:59
  %20 = extractvalue %dx.types.CBufRet.f32 %17, 2, !dbg !151 ; line:44 col:59
  %21 = extractvalue %dx.types.CBufRet.f32 %17, 3, !dbg !151 ; line:44 col:59
  %22 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %gFrameConstants_cbuffer, i32 19), !dbg !151 ; line:44 col:59  ; CBufferLoadLegacy(handle,regIndex)
  %23 = extractvalue %dx.types.CBufRet.f32 %22, 0, !dbg !151 ; line:44 col:59
  %24 = extractvalue %dx.types.CBufRet.f32 %22, 1, !dbg !151 ; line:44 col:59
  %25 = extractvalue %dx.types.CBufRet.f32 %22, 2, !dbg !151 ; line:44 col:59
  %26 = extractvalue %dx.types.CBufRet.f32 %22, 3, !dbg !151 ; line:44 col:59
  %27 = fmul fast float %4, %8, !dbg !152 ; line:44 col:16
  %FMad11 = call float @dx.op.tertiary.f32(i32 46, float %5, float %13, float %27), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad10 = call float @dx.op.tertiary.f32(i32 46, float %6, float %18, float %FMad11), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad9 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %23, float %FMad10), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %28 = fmul fast float %4, %9, !dbg !152 ; line:44 col:16
  %FMad8 = call float @dx.op.tertiary.f32(i32 46, float %5, float %14, float %28), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad7 = call float @dx.op.tertiary.f32(i32 46, float %6, float %19, float %FMad8), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad6 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %24, float %FMad7), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %29 = fmul fast float %4, %10, !dbg !152 ; line:44 col:16
  %FMad5 = call float @dx.op.tertiary.f32(i32 46, float %5, float %15, float %29), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad4 = call float @dx.op.tertiary.f32(i32 46, float %6, float %20, float %FMad5), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad3 = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %25, float %FMad4), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %30 = fmul fast float %4, %11, !dbg !152 ; line:44 col:16
  %FMad2 = call float @dx.op.tertiary.f32(i32 46, float %5, float %16, float %30), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad1 = call float @dx.op.tertiary.f32(i32 46, float %6, float %21, float %FMad2), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %FMad = call float @dx.op.tertiary.f32(i32 46, float 1.000000e+00, float %26, float %FMad1), !dbg !152 ; line:44 col:16  ; FMad(a,b,c)
  %31 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !153 ; line:44 col:14
  call void @llvm.dbg.value(metadata float %FMad9, i64 0, metadata !141, metadata !147), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad6, i64 0, metadata !141, metadata !148), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad3, i64 0, metadata !141, metadata !150), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad, i64 0, metadata !141, metadata !149), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  %32 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !154 ; line:45 col:17
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !141, metadata !142), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !141, metadata !144), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !141, metadata !145), !dbg !143 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"VS"
  %33 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !155 ; line:46 col:12
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %FMad9), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %FMad6), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %FMad3), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float %FMad), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 0, float %1), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 1, float %2), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 2, float %3), !dbg !155 ; line:46 col:12  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  %34 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !156 ; line:46 col:5
  ret void, !dbg !156 ; line:46 col:5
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
!llvm.module.flags = !{!93, !94}
!llvm.ident = !{!95}
!dx.source.contents = !{!96}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!97}
!dx.source.args = !{!98}
!dx.version = !{!99}
!dx.valver = !{!100}
!dx.shaderModel = !{!101}
!dx.resources = !{!102}
!dx.typeAnnotations = !{!105, !123}
!dx.viewIdState = !{!126}
!dx.entryPoints = !{!127}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !16, globals: !44)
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
!16 = !{!17}
!17 = !DISubprogram(name: "VS", scope: !1, file: !1, line: 41, type: !18, isLocal: false, isDefinition: true, scopeLine: 42, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @VS)
!18 = !DISubroutineType(types: !19)
!19 = !{!20, !32}
!20 = !DICompositeType(tag: DW_TAG_structure_type, name: "VertexOut", file: !1, line: 32, size: 224, align: 32, elements: !21)
!21 = !{!22, !23}
!22 = !DIDerivedType(tag: DW_TAG_member, name: "pos", scope: !20, file: !1, line: 34, baseType: !4, size: 128, align: 32)
!23 = !DIDerivedType(tag: DW_TAG_member, name: "normal", scope: !20, file: !1, line: 35, baseType: !24, size: 96, align: 32, offset: 128)
!24 = !DIDerivedType(tag: DW_TAG_typedef, name: "float3", file: !1, baseType: !25)
!25 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 3>", file: !1, size: 96, align: 32, elements: !26, templateParams: !30)
!26 = !{!27, !28, !29}
!27 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !25, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!28 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !25, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!29 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !25, file: !1, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!30 = !{!13, !31}
!31 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 3)
!32 = !DICompositeType(tag: DW_TAG_structure_type, name: "VertexIn", file: !1, line: 25, size: 256, align: 32, elements: !33)
!33 = !{!34, !35, !36}
!34 = !DIDerivedType(tag: DW_TAG_member, name: "pos", scope: !32, file: !1, line: 27, baseType: !24, size: 96, align: 32)
!35 = !DIDerivedType(tag: DW_TAG_member, name: "normal", scope: !32, file: !1, line: 28, baseType: !24, size: 96, align: 32, offset: 96)
!36 = !DIDerivedType(tag: DW_TAG_member, name: "uv", scope: !32, file: !1, line: 29, baseType: !37, size: 64, align: 32, offset: 192)
!37 = !DIDerivedType(tag: DW_TAG_typedef, name: "float2", file: !1, baseType: !38)
!38 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 2>", file: !1, size: 64, align: 32, elements: !39, templateParams: !42)
!39 = !{!40, !41}
!40 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !38, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!41 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !38, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!42 = !{!13, !43}
!43 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 2)
!44 = !{!45, !86}
!45 = !DIGlobalVariable(name: "gFrameConstants", linkageName: "\01?gFrameConstants@@3U?$ConstantBuffer@UFrameConstants@@@@A", scope: !0, file: !1, line: 38, type: !46, isLocal: false, isDefinition: true)
!46 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<FrameConstants>", file: !1, line: 38, size: 32, align: 32, elements: !2, templateParams: !47)
!47 = !{!48}
!48 = !DITemplateTypeParameter(name: "T", type: !49)
!49 = !DICompositeType(tag: DW_TAG_structure_type, name: "FrameConstants", file: !1, line: 3, size: 3456, align: 32, elements: !50)
!50 = !{!51, !74, !75, !76, !77, !78, !79, !80, !81, !82, !83, !84, !85}
!51 = !DIDerivedType(tag: DW_TAG_member, name: "view", scope: !49, file: !1, line: 5, baseType: !52, size: 512, align: 32)
!52 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 38, baseType: !53)
!53 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 38, size: 512, align: 32, elements: !54, templateParams: !71)
!54 = !{!55, !56, !57, !58, !59, !60, !61, !62, !63, !64, !65, !66, !67, !68, !69, !70}
!55 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!56 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!57 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!58 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!59 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!60 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!61 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!62 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!63 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!64 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!65 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!66 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!67 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!68 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!69 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!70 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !53, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!71 = !{!13, !72, !73}
!72 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!73 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!74 = !DIDerivedType(tag: DW_TAG_member, name: "invView", scope: !49, file: !1, line: 6, baseType: !52, size: 512, align: 32, offset: 512)
!75 = !DIDerivedType(tag: DW_TAG_member, name: "proj", scope: !49, file: !1, line: 7, baseType: !52, size: 512, align: 32, offset: 1024)
!76 = !DIDerivedType(tag: DW_TAG_member, name: "invProj", scope: !49, file: !1, line: 8, baseType: !52, size: 512, align: 32, offset: 1536)
!77 = !DIDerivedType(tag: DW_TAG_member, name: "viewProj", scope: !49, file: !1, line: 9, baseType: !52, size: 512, align: 32, offset: 2048)
!78 = !DIDerivedType(tag: DW_TAG_member, name: "invViewProj", scope: !49, file: !1, line: 10, baseType: !52, size: 512, align: 32, offset: 2560)
!79 = !DIDerivedType(tag: DW_TAG_member, name: "viewPos", scope: !49, file: !1, line: 11, baseType: !4, size: 128, align: 32, offset: 3072)
!80 = !DIDerivedType(tag: DW_TAG_member, name: "renderTargetSize", scope: !49, file: !1, line: 12, baseType: !37, size: 64, align: 32, offset: 3200)
!81 = !DIDerivedType(tag: DW_TAG_member, name: "invRenderTargetSize", scope: !49, file: !1, line: 13, baseType: !37, size: 64, align: 32, offset: 3264)
!82 = !DIDerivedType(tag: DW_TAG_member, name: "nearZ", scope: !49, file: !1, line: 14, baseType: !8, size: 32, align: 32, offset: 3328)
!83 = !DIDerivedType(tag: DW_TAG_member, name: "farZ", scope: !49, file: !1, line: 15, baseType: !8, size: 32, align: 32, offset: 3360)
!84 = !DIDerivedType(tag: DW_TAG_member, name: "totalTime", scope: !49, file: !1, line: 16, baseType: !8, size: 32, align: 32, offset: 3392)
!85 = !DIDerivedType(tag: DW_TAG_member, name: "deltaTime", scope: !49, file: !1, line: 17, baseType: !8, size: 32, align: 32, offset: 3424)
!86 = !DIGlobalVariable(name: "gObjectConstants", linkageName: "\01?gObjectConstants@@3U?$ConstantBuffer@UObjectConstants@@@@A", scope: !0, file: !1, line: 39, type: !87, isLocal: false, isDefinition: true)
!87 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<ObjectConstants>", file: !1, line: 39, size: 32, align: 32, elements: !2, templateParams: !88)
!88 = !{!89}
!89 = !DITemplateTypeParameter(name: "T", type: !90)
!90 = !DICompositeType(tag: DW_TAG_structure_type, name: "ObjectConstants", file: !1, line: 20, size: 512, align: 32, elements: !91)
!91 = !{!92}
!92 = !DIDerivedType(tag: DW_TAG_member, name: "world", scope: !90, file: !1, line: 22, baseType: !52, size: 512, align: 32)
!93 = !{i32 2, !"Dwarf Version", i32 4}
!94 = !{i32 2, !"Debug Info Version", i32 3}
!95 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!96 = !{!"Assets\5CShaders\5CBasic.hlsl", !"#pragma pack_matrix(row_major)\0D\0A\0D\0Astruct FrameConstants\0D\0A{\0D\0A    float4x4 view;\0D\0A    float4x4 invView;\0D\0A    float4x4 proj;\0D\0A    float4x4 invProj;\0D\0A    float4x4 viewProj;\0D\0A    float4x4 invViewProj;\0D\0A    float4 viewPos;\0D\0A    float2 renderTargetSize;\0D\0A    float2 invRenderTargetSize;\0D\0A    float nearZ;\0D\0A    float farZ;\0D\0A    float totalTime;\0D\0A    float deltaTime;\0D\0A};\0D\0A\0D\0Astruct ObjectConstants\0D\0A{\0D\0A    float4x4 world;\0D\0A};\0D\0A\0D\0Astruct VertexIn\0D\0A{\0D\0A    float3 pos : POSITION;\0D\0A    float3 normal : NORMAL;\0D\0A    float2 uv : UV;\0D\0A};\0D\0A\0D\0Astruct VertexOut\0D\0A{\0D\0A    float4 pos : SV_POSITION;\0D\0A    float3 normal : TEXCOORD0;\0D\0A};\0D\0A\0D\0AConstantBuffer<FrameConstants> gFrameConstants : register(b1);\0D\0AConstantBuffer<ObjectConstants> gObjectConstants : register(b0);\0D\0A\0D\0AVertexOut VS(VertexIn vin)\0D\0A{\0D\0A    VertexOut vout;\0D\0A    vout.pos = mul(float4(vin.pos, 1.0f), gFrameConstants.viewProj);\0D\0A    vout.normal = vin.normal;\0D\0A    return vout;\0D\0A}\0D\0A\0D\0Afloat4 PS(VertexOut vout) : SV_TARGET\0D\0A{\0D\0A    return float4(normalize(vout.normal) * 0.5f + 0.5f, 1.0f);\0D\0A}\0D\0A"}
!97 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!98 = !{!"-E", !"VS", !"-T", !"vs_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_vs.cso", !"-Qembed_debug"}
!99 = !{i32 1, i32 0}
!100 = !{i32 1, i32 8}
!101 = !{!"vs", i32 6, i32 0}
!102 = !{null, null, !103, null}
!103 = !{!104}
!104 = !{i32 0, %hostlayout.gFrameConstants* undef, !"gFrameConstants", i32 0, i32 1, i32 1, i32 432, null}
!105 = !{i32 0, %hostlayout.struct.FrameConstants undef, !106, %hostlayout.gFrameConstants undef, !121}
!106 = !{i32 432, !107, !109, !110, !111, !112, !113, !114, !115, !116, !117, !118, !119, !120}
!107 = !{i32 6, !"view", i32 2, !108, i32 3, i32 0, i32 7, i32 9}
!108 = !{i32 4, i32 4, i32 1}
!109 = !{i32 6, !"invView", i32 2, !108, i32 3, i32 64, i32 7, i32 9}
!110 = !{i32 6, !"proj", i32 2, !108, i32 3, i32 128, i32 7, i32 9}
!111 = !{i32 6, !"invProj", i32 2, !108, i32 3, i32 192, i32 7, i32 9}
!112 = !{i32 6, !"viewProj", i32 2, !108, i32 3, i32 256, i32 7, i32 9}
!113 = !{i32 6, !"invViewProj", i32 2, !108, i32 3, i32 320, i32 7, i32 9}
!114 = !{i32 6, !"viewPos", i32 3, i32 384, i32 7, i32 9}
!115 = !{i32 6, !"renderTargetSize", i32 3, i32 400, i32 7, i32 9}
!116 = !{i32 6, !"invRenderTargetSize", i32 3, i32 408, i32 7, i32 9}
!117 = !{i32 6, !"nearZ", i32 3, i32 416, i32 7, i32 9}
!118 = !{i32 6, !"farZ", i32 3, i32 420, i32 7, i32 9}
!119 = !{i32 6, !"totalTime", i32 3, i32 424, i32 7, i32 9}
!120 = !{i32 6, !"deltaTime", i32 3, i32 428, i32 7, i32 9}
!121 = !{i32 432, !122}
!122 = !{i32 6, !"gFrameConstants", i32 3, i32 0}
!123 = !{i32 1, void ()* @VS, !124}
!124 = !{!125}
!125 = !{i32 0, !2, !2}
!126 = !{[12 x i32] [i32 10, i32 7, i32 15, i32 15, i32 15, i32 0, i32 16, i32 32, i32 64, i32 0, i32 0, i32 0]}
!127 = !{void ()* @VS, !"VS", !128, !102, !139}
!128 = !{!129, !135, null}
!129 = !{!130, !133, !134}
!130 = !{i32 0, !"POSITION", i8 9, i8 0, !131, i8 0, i32 1, i8 3, i32 0, i8 0, !132}
!131 = !{i32 0}
!132 = !{i32 3, i32 7}
!133 = !{i32 1, !"NORMAL", i8 9, i8 0, !131, i8 0, i32 1, i8 3, i32 1, i8 0, !132}
!134 = !{i32 2, !"UV", i8 9, i8 0, !131, i8 0, i32 1, i8 2, i32 2, i8 0, null}
!135 = !{!136, !138}
!136 = !{i32 0, !"SV_Position", i8 9, i8 3, !131, i8 4, i32 1, i8 4, i32 0, i8 0, !137}
!137 = !{i32 3, i32 15}
!138 = !{i32 1, !"TEXCOORD", i8 9, i8 0, !131, i8 2, i32 1, i8 3, i32 1, i8 0, !132}
!139 = !{i32 0, i64 1}
!140 = !DILocation(line: 41, column: 23, scope: !17)
!141 = !DILocalVariable(tag: DW_TAG_auto_variable, name: "vout", scope: !17, file: !1, line: 43, type: !20)
!142 = !DIExpression(DW_OP_bit_piece, 128, 32)
!143 = !DILocation(line: 43, column: 15, scope: !17)
!144 = !DIExpression(DW_OP_bit_piece, 160, 32)
!145 = !DIExpression(DW_OP_bit_piece, 192, 32)
!146 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "vin", arg: 1, scope: !17, file: !1, line: 41, type: !32)
!147 = !DIExpression(DW_OP_bit_piece, 0, 32)
!148 = !DIExpression(DW_OP_bit_piece, 32, 32)
!149 = !DIExpression(DW_OP_bit_piece, 96, 32)
!150 = !DIExpression(DW_OP_bit_piece, 64, 32)
!151 = !DILocation(line: 44, column: 59, scope: !17)
!152 = !DILocation(line: 44, column: 16, scope: !17)
!153 = !DILocation(line: 44, column: 14, scope: !17)
!154 = !DILocation(line: 45, column: 17, scope: !17)
!155 = !DILocation(line: 46, column: 12, scope: !17)
!156 = !DILocation(line: 46, column: 5, scope: !17)
