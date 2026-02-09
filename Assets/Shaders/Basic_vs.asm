;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; POSITION                 0   xyz         0     NONE   float   xyz 
; COLOR                    0   xyzw        1     NONE   float   xyzw
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float   xyzw
; COLOR                    0   xyzw        1     NONE   float   xyzw
;
; shader debug name: 81d4dee9343abcdaa6f21ce15d4eba31.pdb
; shader hash: 81d4dee9343abcdaa6f21ce15d4eba31
;
; Pipeline Runtime Information: 
;
;PSVRuntimeInfo:
; Vertex Shader
; OutputPositionPresent=1
; MinimumExpectedWaveLaneCount: 0
; MaximumExpectedWaveLaneCount: 4294967295
; UsesViewID: false
; SigInputElements: 2
; SigOutputElements: 2
; SigPatchConstOrPrimElements: 0
; SigInputVectors: 2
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
; COLOR                    0                              
;
; Output signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; SV_Position              0          noperspective       
; COLOR                    0                 linear       
;
; Buffer Definitions:
;
; cbuffer g_matrices
; {
;
;   struct hostlayout.g_matrices
;   {
;
;       struct hostlayout.struct.Matrices
;       {
;
;           column_major float4x4 worldViewProj;      ; Offset:    0
;       
;       } g_matrices;                                 ; Offset:    0
;
;   
;   } g_matrices;                                     ; Offset:    0 Size:    64
;
; }
;
;
; Resource Bindings:
;
; Name                                 Type  Format         Dim      ID      HLSL Bind  Count
; ------------------------------ ---------- ------- ----------- ------- -------------- ------
; g_matrices                        cbuffer      NA          NA     CB0            cb0     1
;
;
; ViewId state:
;
; Number of inputs: 8, outputs: 8
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 0, 1, 2 }
;   output 1 depends on inputs: { 0, 1, 2 }
;   output 2 depends on inputs: { 0, 1, 2 }
;   output 3 depends on inputs: { 0, 1, 2 }
;   output 4 depends on inputs: { 4 }
;   output 5 depends on inputs: { 5 }
;   output 6 depends on inputs: { 6 }
;   output 7 depends on inputs: { 7 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

%dx.types.Handle = type { i8* }
%dx.types.CBufRet.f32 = type { float, float, float, float }
%hostlayout.g_matrices = type { %hostlayout.struct.Matrices }
%hostlayout.struct.Matrices = type { [4 x <4 x float>] }

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

define void @VS() {
  %g_matrices_cbuffer = call %dx.types.Handle @dx.op.createHandle(i32 57, i8 2, i32 0, i32 0, i1 false)  ; CreateHandle(resourceClass,rangeId,index,nonUniformIndex)
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !94, metadata !95), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !94, metadata !97), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !94, metadata !98), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 3, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !94, metadata !99), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  %5 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 0, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !100, metadata !95), !dbg !101 ; var:"iPos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  %6 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 1, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !100, metadata !97), !dbg !101 ; var:"iPos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  %7 = call float @dx.op.loadInput.f32(i32 4, i32 0, i32 0, i8 2, i32 undef)  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !94, metadata !95), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !94, metadata !97), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !94, metadata !98), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !94, metadata !99), !dbg !96 ; var:"iColor" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %5, i64 0, metadata !100, metadata !95), !dbg !101 ; var:"iPos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %6, i64 0, metadata !100, metadata !97), !dbg !101 ; var:"iPos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %7, i64 0, metadata !100, metadata !98), !dbg !101 ; var:"iPos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  %8 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %g_matrices_cbuffer, i32 0), !dbg !102 ; line:11 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %9 = extractvalue %dx.types.CBufRet.f32 %8, 0, !dbg !102 ; line:11 col:26
  %10 = extractvalue %dx.types.CBufRet.f32 %8, 1, !dbg !102 ; line:11 col:26
  %11 = extractvalue %dx.types.CBufRet.f32 %8, 2, !dbg !102 ; line:11 col:26
  %12 = extractvalue %dx.types.CBufRet.f32 %8, 3, !dbg !102 ; line:11 col:26
  %13 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %g_matrices_cbuffer, i32 1), !dbg !102 ; line:11 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %14 = extractvalue %dx.types.CBufRet.f32 %13, 0, !dbg !102 ; line:11 col:26
  %15 = extractvalue %dx.types.CBufRet.f32 %13, 1, !dbg !102 ; line:11 col:26
  %16 = extractvalue %dx.types.CBufRet.f32 %13, 2, !dbg !102 ; line:11 col:26
  %17 = extractvalue %dx.types.CBufRet.f32 %13, 3, !dbg !102 ; line:11 col:26
  %18 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %g_matrices_cbuffer, i32 2), !dbg !102 ; line:11 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %19 = extractvalue %dx.types.CBufRet.f32 %18, 0, !dbg !102 ; line:11 col:26
  %20 = extractvalue %dx.types.CBufRet.f32 %18, 1, !dbg !102 ; line:11 col:26
  %21 = extractvalue %dx.types.CBufRet.f32 %18, 2, !dbg !102 ; line:11 col:26
  %22 = extractvalue %dx.types.CBufRet.f32 %18, 3, !dbg !102 ; line:11 col:26
  %23 = call %dx.types.CBufRet.f32 @dx.op.cbufferLoadLegacy.f32(i32 59, %dx.types.Handle %g_matrices_cbuffer, i32 3), !dbg !102 ; line:11 col:26  ; CBufferLoadLegacy(handle,regIndex)
  %24 = extractvalue %dx.types.CBufRet.f32 %23, 0, !dbg !102 ; line:11 col:26
  %25 = extractvalue %dx.types.CBufRet.f32 %23, 1, !dbg !102 ; line:11 col:26
  %26 = extractvalue %dx.types.CBufRet.f32 %23, 2, !dbg !102 ; line:11 col:26
  %27 = extractvalue %dx.types.CBufRet.f32 %23, 3, !dbg !102 ; line:11 col:26
  %28 = fmul fast float %9, %5, !dbg !103 ; line:11 col:11
  %FMad11 = call float @dx.op.tertiary.f32(i32 46, float %14, float %6, float %28), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad10 = call float @dx.op.tertiary.f32(i32 46, float %19, float %7, float %FMad11), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad9 = call float @dx.op.tertiary.f32(i32 46, float %24, float 1.000000e+00, float %FMad10), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %29 = fmul fast float %10, %5, !dbg !103 ; line:11 col:11
  %FMad8 = call float @dx.op.tertiary.f32(i32 46, float %15, float %6, float %29), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad7 = call float @dx.op.tertiary.f32(i32 46, float %20, float %7, float %FMad8), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad6 = call float @dx.op.tertiary.f32(i32 46, float %25, float 1.000000e+00, float %FMad7), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %30 = fmul fast float %11, %5, !dbg !103 ; line:11 col:11
  %FMad5 = call float @dx.op.tertiary.f32(i32 46, float %16, float %6, float %30), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad4 = call float @dx.op.tertiary.f32(i32 46, float %21, float %7, float %FMad5), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad3 = call float @dx.op.tertiary.f32(i32 46, float %26, float 1.000000e+00, float %FMad4), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %31 = fmul fast float %12, %5, !dbg !103 ; line:11 col:11
  %FMad2 = call float @dx.op.tertiary.f32(i32 46, float %17, float %6, float %31), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad1 = call float @dx.op.tertiary.f32(i32 46, float %22, float %7, float %FMad2), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %FMad = call float @dx.op.tertiary.f32(i32 46, float %27, float 1.000000e+00, float %FMad1), !dbg !103 ; line:11 col:11  ; FMad(a,b,c)
  %32 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !104 ; line:11 col:9
  call void @llvm.dbg.value(metadata float %FMad9, i64 0, metadata !105, metadata !95), !dbg !104 ; var:"oPos" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad6, i64 0, metadata !105, metadata !97), !dbg !104 ; var:"oPos" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad3, i64 0, metadata !105, metadata !98), !dbg !104 ; var:"oPos" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %FMad, i64 0, metadata !105, metadata !99), !dbg !104 ; var:"oPos" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %FMad9), !dbg !104 ; line:11 col:9  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %FMad6), !dbg !104 ; line:11 col:9  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %FMad3), !dbg !104 ; line:11 col:9  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float %FMad), !dbg !104 ; line:11 col:9  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  %33 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !106 ; line:12 col:11
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !107, metadata !95), !dbg !106 ; var:"oColor" !DIExpression(DW_OP_bit_piece, 0, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !107, metadata !97), !dbg !106 ; var:"oColor" !DIExpression(DW_OP_bit_piece, 32, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !107, metadata !98), !dbg !106 ; var:"oColor" !DIExpression(DW_OP_bit_piece, 64, 32) func:"VS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !107, metadata !99), !dbg !106 ; var:"oColor" !DIExpression(DW_OP_bit_piece, 96, 32) func:"VS"
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 0, float %1), !dbg !106 ; line:12 col:11  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 1, float %2), !dbg !106 ; line:12 col:11  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 2, float %3), !dbg !106 ; line:12 col:11  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 1, i32 0, i8 3, float %4), !dbg !106 ; line:12 col:11  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  %34 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !108 ; line:13 col:1
  ret void, !dbg !108 ; line:13 col:1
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
!llvm.module.flags = !{!60, !61}
!llvm.ident = !{!62}
!dx.source.contents = !{!63}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!64}
!dx.source.args = !{!65}
!dx.version = !{!66}
!dx.valver = !{!67}
!dx.shaderModel = !{!68}
!dx.resources = !{!69}
!dx.typeAnnotations = !{!72, !78}
!dx.viewIdState = !{!81}
!dx.entryPoints = !{!82}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !16, globals: !30)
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
!17 = !DISubprogram(name: "VS", scope: !1, file: !1, line: 8, type: !18, isLocal: false, isDefinition: true, scopeLine: 10, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @VS)
!18 = !DISubroutineType(types: !19)
!19 = !{null, !20, !4, !28, !28}
!20 = !DIDerivedType(tag: DW_TAG_typedef, name: "float3", file: !1, baseType: !21)
!21 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 3>", file: !1, size: 96, align: 32, elements: !22, templateParams: !26)
!22 = !{!23, !24, !25}
!23 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !21, file: !1, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!24 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !21, file: !1, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!25 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !21, file: !1, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!26 = !{!13, !27}
!27 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 3)
!28 = !DIDerivedType(tag: DW_TAG_restrict_type, baseType: !29)
!29 = !DIDerivedType(tag: DW_TAG_reference_type, baseType: !4)
!30 = !{!31}
!31 = !DIGlobalVariable(name: "g_matrices", linkageName: "\01?g_matrices@@3U?$ConstantBuffer@UMatrices@@@@A", scope: !0, file: !1, line: 6, type: !32, isLocal: false, isDefinition: true)
!32 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<Matrices>", file: !1, line: 6, size: 32, align: 32, elements: !2, templateParams: !33)
!33 = !{!34}
!34 = !DITemplateTypeParameter(name: "T", type: !35)
!35 = !DICompositeType(tag: DW_TAG_structure_type, name: "Matrices", file: !1, line: 1, size: 512, align: 32, elements: !36)
!36 = !{!37}
!37 = !DIDerivedType(tag: DW_TAG_member, name: "worldViewProj", scope: !35, file: !1, line: 3, baseType: !38, size: 512, align: 32)
!38 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 6, baseType: !39)
!39 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 6, size: 512, align: 32, elements: !40, templateParams: !57)
!40 = !{!41, !42, !43, !44, !45, !46, !47, !48, !49, !50, !51, !52, !53, !54, !55, !56}
!41 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!42 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!43 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!44 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!45 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!46 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!47 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!48 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!49 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!50 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!51 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!52 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!53 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!54 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!55 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!56 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !39, file: !1, line: 6, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!57 = !{!13, !58, !59}
!58 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!59 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!60 = !{i32 2, !"Dwarf Version", i32 4}
!61 = !{i32 2, !"Debug Info Version", i32 3}
!62 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!63 = !{!"Assets\5CShaders\5CBasic.hlsl", !"struct Matrices\0D\0A{\0D\0A    float4x4 worldViewProj;\0D\0A};\0D\0A\0D\0AConstantBuffer<Matrices> g_matrices : register(b0);\0D\0A\0D\0Avoid VS(float3 iPos : POSITION, float4 iColor : COLOR, \0D\0A        out float4 oPos : SV_POSITION, out float4 oColor : COLOR)\0D\0A{\0D\0A   oPos = mul(g_matrices.worldViewProj, float4(iPos, 1.0f));\0D\0A   oColor = iColor;\0D\0A}\0D\0A\0D\0Afloat4 PS(float4 pos : SV_POSITION, float4 color : COLOR) : SV_TARGET\0D\0A{\0D\0A    return color;\0D\0A}\0D\0A"}
!64 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!65 = !{!"-E", !"VS", !"-T", !"vs_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_vs.cso", !"-Qembed_debug"}
!66 = !{i32 1, i32 0}
!67 = !{i32 1, i32 8}
!68 = !{!"vs", i32 6, i32 0}
!69 = !{null, null, !70, null}
!70 = !{!71}
!71 = !{i32 0, %hostlayout.g_matrices* undef, !"g_matrices", i32 0, i32 0, i32 1, i32 64, null}
!72 = !{i32 0, %hostlayout.struct.Matrices undef, !73, %hostlayout.g_matrices undef, !76}
!73 = !{i32 64, !74}
!74 = !{i32 6, !"worldViewProj", i32 2, !75, i32 3, i32 0, i32 7, i32 9}
!75 = !{i32 4, i32 4, i32 2}
!76 = !{i32 64, !77}
!77 = !{i32 6, !"g_matrices", i32 3, i32 0}
!78 = !{i32 1, void ()* @VS, !79}
!79 = !{!80}
!80 = !{i32 0, !2, !2}
!81 = !{[10 x i32] [i32 8, i32 8, i32 15, i32 15, i32 15, i32 0, i32 16, i32 32, i32 64, i32 128]}
!82 = !{void ()* @VS, !"VS", !83, !69, !93}
!83 = !{!84, !90, null}
!84 = !{!85, !88}
!85 = !{i32 0, !"POSITION", i8 9, i8 0, !86, i8 0, i32 1, i8 3, i32 0, i8 0, !87}
!86 = !{i32 0}
!87 = !{i32 3, i32 7}
!88 = !{i32 1, !"COLOR", i8 9, i8 0, !86, i8 0, i32 1, i8 4, i32 1, i8 0, !89}
!89 = !{i32 3, i32 15}
!90 = !{!91, !92}
!91 = !{i32 0, !"SV_Position", i8 9, i8 3, !86, i8 4, i32 1, i8 4, i32 0, i8 0, !89}
!92 = !{i32 1, !"COLOR", i8 9, i8 0, !86, i8 2, i32 1, i8 4, i32 1, i8 0, !89}
!93 = !{i32 0, i64 1}
!94 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "iColor", arg: 2, scope: !17, file: !1, line: 8, type: !4)
!95 = !DIExpression(DW_OP_bit_piece, 0, 32)
!96 = !DILocation(line: 8, column: 40, scope: !17)
!97 = !DIExpression(DW_OP_bit_piece, 32, 32)
!98 = !DIExpression(DW_OP_bit_piece, 64, 32)
!99 = !DIExpression(DW_OP_bit_piece, 96, 32)
!100 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "iPos", arg: 1, scope: !17, file: !1, line: 8, type: !20)
!101 = !DILocation(line: 8, column: 16, scope: !17)
!102 = !DILocation(line: 11, column: 26, scope: !17)
!103 = !DILocation(line: 11, column: 11, scope: !17)
!104 = !DILocation(line: 11, column: 9, scope: !17)
!105 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "oPos", arg: 3, scope: !17, file: !1, line: 9, type: !4)
!106 = !DILocation(line: 12, column: 11, scope: !17)
!107 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "oColor", arg: 4, scope: !17, file: !1, line: 9, type: !4)
!108 = !DILocation(line: 13, column: 1, scope: !17)
