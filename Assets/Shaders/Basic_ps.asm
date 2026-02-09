;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float       
; COLOR                    0   xyzw        1     NONE   float   xyzw
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Target                0   xyzw        0   TARGET   float   xyzw
;
; shader debug name: ee35ad4ef118e4f63c5f77c96af48b99.pdb
; shader hash: ee35ad4ef118e4f63c5f77c96af48b99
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
; SigInputElements: 2
; SigOutputElements: 1
; SigPatchConstOrPrimElements: 0
; SigInputVectors: 2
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
; COLOR                    0                 linear       
;
; Output signature:
;
; Name                 Index             InterpMode DynIdx
; -------------------- ----- ---------------------- ------
; SV_Target                0                              
;
; Buffer Definitions:
;
;
; Resource Bindings:
;
; Name                                 Type  Format         Dim      ID      HLSL Bind  Count
; ------------------------------ ---------- ------- ----------- ------- -------------- ------
;
;
; ViewId state:
;
; Number of inputs: 8, outputs: 4
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 4 }
;   output 1 depends on inputs: { 5 }
;   output 2 depends on inputs: { 6 }
;   output 3 depends on inputs: { 7 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

define void @PS() {
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef), !dbg !72 ; line:15 col:44  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !73, metadata !74), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef), !dbg !72 ; line:15 col:44  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !73, metadata !75), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef), !dbg !72 ; line:15 col:44  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !73, metadata !76), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  %4 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 3, i32 undef), !dbg !72 ; line:15 col:44  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !73, metadata !74), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 0, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !73, metadata !75), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 32, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !73, metadata !76), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 64, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %4, i64 0, metadata !73, metadata !77), !dbg !72 ; var:"color" !DIExpression(DW_OP_bit_piece, 96, 32) func:"PS"
  %5 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !78 ; line:17 col:5
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %1), !dbg !78 ; line:17 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %2), !dbg !78 ; line:17 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %3), !dbg !78 ; line:17 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float %4), !dbg !78 ; line:17 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  ret void, !dbg !78 ; line:17 col:5
}

; Function Attrs: nounwind readnone
declare void @llvm.dbg.value(metadata, i64, metadata, metadata) #0

; Function Attrs: nounwind readnone
declare float @dx.op.loadInput.f32(i32, i32, i32, i8, i32) #0

; Function Attrs: nounwind
declare void @dx.op.storeOutput.f32(i32, i32, i32, i8, float) #1

attributes #0 = { nounwind readnone }
attributes #1 = { nounwind }

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!49, !50}
!llvm.ident = !{!51}
!dx.source.contents = !{!52}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!53}
!dx.source.args = !{!54}
!dx.version = !{!55}
!dx.valver = !{!56}
!dx.shaderModel = !{!57}
!dx.typeAnnotations = !{!58}
!dx.viewIdState = !{!61}
!dx.entryPoints = !{!62}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, subprograms: !3, globals: !19)
!1 = !DIFile(filename: "Assets\5CShaders\5CBasic.hlsl", directory: "")
!2 = !{}
!3 = !{!4}
!4 = !DISubprogram(name: "PS", scope: !1, file: !1, line: 15, type: !5, isLocal: false, isDefinition: true, scopeLine: 16, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @PS)
!5 = !DISubroutineType(types: !6)
!6 = !{!7, !7, !7}
!7 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4", file: !1, baseType: !8)
!8 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 4>", file: !1, size: 128, align: 32, elements: !9, templateParams: !15)
!9 = !{!10, !12, !13, !14}
!10 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !8, file: !1, baseType: !11, size: 32, align: 32, flags: DIFlagPublic)
!11 = !DIBasicType(name: "float", size: 32, align: 32, encoding: DW_ATE_float)
!12 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !8, file: !1, baseType: !11, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!13 = !DIDerivedType(tag: DW_TAG_member, name: "z", scope: !8, file: !1, baseType: !11, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!14 = !DIDerivedType(tag: DW_TAG_member, name: "w", scope: !8, file: !1, baseType: !11, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!15 = !{!16, !17}
!16 = !DITemplateTypeParameter(name: "element", type: !11)
!17 = !DITemplateValueParameter(name: "element_count", type: !18, value: i32 4)
!18 = !DIBasicType(name: "int", size: 32, align: 32, encoding: DW_ATE_signed)
!19 = !{!20}
!20 = !DIGlobalVariable(name: "g_matrices", linkageName: "\01?g_matrices@@3U?$ConstantBuffer@UMatrices@@@@A", scope: !0, file: !1, line: 6, type: !21, isLocal: false, isDefinition: true)
!21 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<Matrices>", file: !1, line: 6, size: 32, align: 32, elements: !2, templateParams: !22)
!22 = !{!23}
!23 = !DITemplateTypeParameter(name: "T", type: !24)
!24 = !DICompositeType(tag: DW_TAG_structure_type, name: "Matrices", file: !1, line: 1, size: 512, align: 32, elements: !25)
!25 = !{!26}
!26 = !DIDerivedType(tag: DW_TAG_member, name: "worldViewProj", scope: !24, file: !1, line: 3, baseType: !27, size: 512, align: 32)
!27 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 6, baseType: !28)
!28 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 6, size: 512, align: 32, elements: !29, templateParams: !46)
!29 = !{!30, !31, !32, !33, !34, !35, !36, !37, !38, !39, !40, !41, !42, !43, !44, !45}
!30 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, flags: DIFlagPublic)
!31 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!32 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!33 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!34 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!35 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!36 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!37 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!38 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!39 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!40 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!41 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!42 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!43 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!44 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!45 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !28, file: !1, line: 6, baseType: !11, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!46 = !{!16, !47, !48}
!47 = !DITemplateValueParameter(name: "row_count", type: !18, value: i32 4)
!48 = !DITemplateValueParameter(name: "col_count", type: !18, value: i32 4)
!49 = !{i32 2, !"Dwarf Version", i32 4}
!50 = !{i32 2, !"Debug Info Version", i32 3}
!51 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!52 = !{!"Assets\5CShaders\5CBasic.hlsl", !"struct Matrices\0D\0A{\0D\0A    float4x4 worldViewProj;\0D\0A};\0D\0A\0D\0AConstantBuffer<Matrices> g_matrices : register(b0);\0D\0A\0D\0Avoid VS(float3 iPos : POSITION, float4 iColor : COLOR, \0D\0A        out float4 oPos : SV_POSITION, out float4 oColor : COLOR)\0D\0A{\0D\0A   oPos = mul(g_matrices.worldViewProj, float4(iPos, 1.0f));\0D\0A   oColor = iColor;\0D\0A}\0D\0A\0D\0Afloat4 PS(float4 pos : SV_POSITION, float4 color : COLOR) : SV_TARGET\0D\0A{\0D\0A    return color;\0D\0A}\0D\0A"}
!53 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!54 = !{!"-E", !"PS", !"-T", !"ps_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_ps.cso", !"-Qembed_debug"}
!55 = !{i32 1, i32 0}
!56 = !{i32 1, i32 8}
!57 = !{!"ps", i32 6, i32 0}
!58 = !{i32 1, void ()* @PS, !59}
!59 = !{!60}
!60 = !{i32 0, !2, !2}
!61 = !{[10 x i32] [i32 8, i32 4, i32 0, i32 0, i32 0, i32 0, i32 1, i32 2, i32 4, i32 8]}
!62 = !{void ()* @PS, !"PS", !63, null, !71}
!63 = !{!64, !69, null}
!64 = !{!65, !67}
!65 = !{i32 0, !"SV_Position", i8 9, i8 3, !66, i8 4, i32 1, i8 4, i32 0, i8 0, null}
!66 = !{i32 0}
!67 = !{i32 1, !"COLOR", i8 9, i8 0, !66, i8 2, i32 1, i8 4, i32 1, i8 0, !68}
!68 = !{i32 3, i32 15}
!69 = !{!70}
!70 = !{i32 0, !"SV_Target", i8 9, i8 16, !66, i8 0, i32 1, i8 4, i32 0, i8 0, !68}
!71 = !{i32 0, i64 1}
!72 = !DILocation(line: 15, column: 44, scope: !4)
!73 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "color", arg: 2, scope: !4, file: !1, line: 15, type: !7)
!74 = !DIExpression(DW_OP_bit_piece, 0, 32)
!75 = !DIExpression(DW_OP_bit_piece, 32, 32)
!76 = !DIExpression(DW_OP_bit_piece, 64, 32)
!77 = !DIExpression(DW_OP_bit_piece, 96, 32)
!78 = !DILocation(line: 17, column: 5, scope: !4)
