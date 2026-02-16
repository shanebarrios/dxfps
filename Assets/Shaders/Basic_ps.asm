;
; Input signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Position              0   xyzw        0      POS   float       
; TEXCOORD                 0   xyz         1     NONE   float   xyz 
;
;
; Output signature:
;
; Name                 Index   Mask Register SysValue  Format   Used
; -------------------- ----- ------ -------- -------- ------- ------
; SV_Target                0   xyzw        0   TARGET   float   xyzw
;
; shader debug name: 3e082328317575cce68dcbc330db8f97.pdb
; shader hash: 3e082328317575cce68dcbc330db8f97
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
; TEXCOORD                 0                 linear       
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
; Number of inputs: 7, outputs: 4
; Outputs dependent on ViewId: {  }
; Inputs contributing to computation of Outputs:
;   output 0 depends on inputs: { 4, 5, 6 }
;   output 1 depends on inputs: { 4, 5, 6 }
;   output 2 depends on inputs: { 4, 5, 6 }
;
target datalayout = "e-m:e-p:32:32-i1:32-i8:32-i16:32-i32:32-i64:64-f16:32-f32:32-f64:64-n8:16:32:64"
target triple = "dxil-ms-dx"

@dx.nothing.a = internal constant [1 x i32] zeroinitializer

define void @PS() {
  %1 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 0, i32 undef), !dbg !112 ; line:49 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !113, metadata !114), !dbg !112 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"PS"
  %2 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 1, i32 undef), !dbg !112 ; line:49 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !113, metadata !115), !dbg !112 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"PS"
  %3 = call float @dx.op.loadInput.f32(i32 4, i32 1, i32 0, i8 2, i32 undef), !dbg !112 ; line:49 col:21  ; LoadInput(inputSigId,rowIndex,colIndex,gsVertexAxis)
  call void @llvm.dbg.value(metadata float %1, i64 0, metadata !113, metadata !114), !dbg !112 ; var:"vout" !DIExpression(DW_OP_bit_piece, 128, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %2, i64 0, metadata !113, metadata !115), !dbg !112 ; var:"vout" !DIExpression(DW_OP_bit_piece, 160, 32) func:"PS"
  call void @llvm.dbg.value(metadata float %3, i64 0, metadata !113, metadata !116), !dbg !112 ; var:"vout" !DIExpression(DW_OP_bit_piece, 192, 32) func:"PS"
  %4 = call float @dx.op.dot3.f32(i32 55, float %1, float %2, float %3, float %1, float %2, float %3), !dbg !117 ; line:51 col:19  ; Dot3(ax,ay,az,bx,by,bz)
  %Rsqrt = call float @dx.op.unary.f32(i32 25, float %4), !dbg !117 ; line:51 col:19  ; Rsqrt(value)
  %.i0 = fmul fast float %1, %Rsqrt, !dbg !117 ; line:51 col:19
  %.i1 = fmul fast float %2, %Rsqrt, !dbg !117 ; line:51 col:19
  %.i2 = fmul fast float %3, %Rsqrt, !dbg !117 ; line:51 col:19
  %.i02 = fmul fast float %.i0, 5.000000e-01, !dbg !118 ; line:51 col:42
  %.i14 = fmul fast float %.i1, 5.000000e-01, !dbg !118 ; line:51 col:42
  %.i26 = fmul fast float %.i2, 5.000000e-01, !dbg !118 ; line:51 col:42
  %.i08 = fadd fast float %.i02, 5.000000e-01, !dbg !119 ; line:51 col:49
  %.i110 = fadd fast float %.i14, 5.000000e-01, !dbg !119 ; line:51 col:49
  %.i212 = fadd fast float %.i26, 5.000000e-01, !dbg !119 ; line:51 col:49
  %5 = load i32, i32* getelementptr inbounds ([1 x i32], [1 x i32]* @dx.nothing.a, i32 0, i32 0), !dbg !120 ; line:51 col:5
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 0, float %.i08), !dbg !120 ; line:51 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 1, float %.i110), !dbg !120 ; line:51 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 2, float %.i212), !dbg !120 ; line:51 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  call void @dx.op.storeOutput.f32(i32 5, i32 0, i32 0, i8 3, float 1.000000e+00), !dbg !120 ; line:51 col:5  ; StoreOutput(outputSigId,rowIndex,colIndex,value)
  ret void, !dbg !120 ; line:51 col:5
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

attributes #0 = { nounwind readnone }
attributes #1 = { nounwind }

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!88, !89}
!llvm.ident = !{!90}
!dx.source.contents = !{!91}
!dx.source.defines = !{!2}
!dx.source.mainFileName = !{!92}
!dx.source.args = !{!93}
!dx.version = !{!94}
!dx.valver = !{!95}
!dx.shaderModel = !{!96}
!dx.typeAnnotations = !{!97}
!dx.viewIdState = !{!100}
!dx.entryPoints = !{!101}

!0 = distinct !DICompileUnit(language: DW_LANG_C_plus_plus, file: !1, producer: "dxcoob 1.8.2502.11 (239921522)", isOptimized: false, runtimeVersion: 0, emissionKind: 1, enums: !2, retainedTypes: !3, subprograms: !16, globals: !32)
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
!17 = !DISubprogram(name: "PS", scope: !1, file: !1, line: 49, type: !18, isLocal: false, isDefinition: true, scopeLine: 50, flags: DIFlagPrototyped, isOptimized: false, function: void ()* @PS)
!18 = !DISubroutineType(types: !19)
!19 = !{!4, !20}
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
!32 = !{!33, !81}
!33 = !DIGlobalVariable(name: "gFrameConstants", linkageName: "\01?gFrameConstants@@3U?$ConstantBuffer@UFrameConstants@@@@A", scope: !0, file: !1, line: 38, type: !34, isLocal: false, isDefinition: true)
!34 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<FrameConstants>", file: !1, line: 38, size: 32, align: 32, elements: !2, templateParams: !35)
!35 = !{!36}
!36 = !DITemplateTypeParameter(name: "T", type: !37)
!37 = !DICompositeType(tag: DW_TAG_structure_type, name: "FrameConstants", file: !1, line: 3, size: 3456, align: 32, elements: !38)
!38 = !{!39, !62, !63, !64, !65, !66, !67, !68, !76, !77, !78, !79, !80}
!39 = !DIDerivedType(tag: DW_TAG_member, name: "view", scope: !37, file: !1, line: 5, baseType: !40, size: 512, align: 32)
!40 = !DIDerivedType(tag: DW_TAG_typedef, name: "float4x4", file: !1, line: 38, baseType: !41)
!41 = !DICompositeType(tag: DW_TAG_class_type, name: "matrix<float, 4, 4>", file: !1, line: 38, size: 512, align: 32, elements: !42, templateParams: !59)
!42 = !{!43, !44, !45, !46, !47, !48, !49, !50, !51, !52, !53, !54, !55, !56, !57, !58}
!43 = !DIDerivedType(tag: DW_TAG_member, name: "_11", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!44 = !DIDerivedType(tag: DW_TAG_member, name: "_12", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!45 = !DIDerivedType(tag: DW_TAG_member, name: "_13", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 64, flags: DIFlagPublic)
!46 = !DIDerivedType(tag: DW_TAG_member, name: "_14", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 96, flags: DIFlagPublic)
!47 = !DIDerivedType(tag: DW_TAG_member, name: "_21", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 128, flags: DIFlagPublic)
!48 = !DIDerivedType(tag: DW_TAG_member, name: "_22", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 160, flags: DIFlagPublic)
!49 = !DIDerivedType(tag: DW_TAG_member, name: "_23", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 192, flags: DIFlagPublic)
!50 = !DIDerivedType(tag: DW_TAG_member, name: "_24", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 224, flags: DIFlagPublic)
!51 = !DIDerivedType(tag: DW_TAG_member, name: "_31", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 256, flags: DIFlagPublic)
!52 = !DIDerivedType(tag: DW_TAG_member, name: "_32", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 288, flags: DIFlagPublic)
!53 = !DIDerivedType(tag: DW_TAG_member, name: "_33", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 320, flags: DIFlagPublic)
!54 = !DIDerivedType(tag: DW_TAG_member, name: "_34", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 352, flags: DIFlagPublic)
!55 = !DIDerivedType(tag: DW_TAG_member, name: "_41", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 384, flags: DIFlagPublic)
!56 = !DIDerivedType(tag: DW_TAG_member, name: "_42", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 416, flags: DIFlagPublic)
!57 = !DIDerivedType(tag: DW_TAG_member, name: "_43", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 448, flags: DIFlagPublic)
!58 = !DIDerivedType(tag: DW_TAG_member, name: "_44", scope: !41, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 480, flags: DIFlagPublic)
!59 = !{!13, !60, !61}
!60 = !DITemplateValueParameter(name: "row_count", type: !15, value: i32 4)
!61 = !DITemplateValueParameter(name: "col_count", type: !15, value: i32 4)
!62 = !DIDerivedType(tag: DW_TAG_member, name: "invView", scope: !37, file: !1, line: 6, baseType: !40, size: 512, align: 32, offset: 512)
!63 = !DIDerivedType(tag: DW_TAG_member, name: "proj", scope: !37, file: !1, line: 7, baseType: !40, size: 512, align: 32, offset: 1024)
!64 = !DIDerivedType(tag: DW_TAG_member, name: "invProj", scope: !37, file: !1, line: 8, baseType: !40, size: 512, align: 32, offset: 1536)
!65 = !DIDerivedType(tag: DW_TAG_member, name: "viewProj", scope: !37, file: !1, line: 9, baseType: !40, size: 512, align: 32, offset: 2048)
!66 = !DIDerivedType(tag: DW_TAG_member, name: "invViewProj", scope: !37, file: !1, line: 10, baseType: !40, size: 512, align: 32, offset: 2560)
!67 = !DIDerivedType(tag: DW_TAG_member, name: "viewPos", scope: !37, file: !1, line: 11, baseType: !4, size: 128, align: 32, offset: 3072)
!68 = !DIDerivedType(tag: DW_TAG_member, name: "renderTargetSize", scope: !37, file: !1, line: 12, baseType: !69, size: 64, align: 32, offset: 3200)
!69 = !DIDerivedType(tag: DW_TAG_typedef, name: "float2", file: !1, line: 38, baseType: !70)
!70 = !DICompositeType(tag: DW_TAG_class_type, name: "vector<float, 2>", file: !1, line: 38, size: 64, align: 32, elements: !71, templateParams: !74)
!71 = !{!72, !73}
!72 = !DIDerivedType(tag: DW_TAG_member, name: "x", scope: !70, file: !1, line: 38, baseType: !8, size: 32, align: 32, flags: DIFlagPublic)
!73 = !DIDerivedType(tag: DW_TAG_member, name: "y", scope: !70, file: !1, line: 38, baseType: !8, size: 32, align: 32, offset: 32, flags: DIFlagPublic)
!74 = !{!13, !75}
!75 = !DITemplateValueParameter(name: "element_count", type: !15, value: i32 2)
!76 = !DIDerivedType(tag: DW_TAG_member, name: "invRenderTargetSize", scope: !37, file: !1, line: 13, baseType: !69, size: 64, align: 32, offset: 3264)
!77 = !DIDerivedType(tag: DW_TAG_member, name: "nearZ", scope: !37, file: !1, line: 14, baseType: !8, size: 32, align: 32, offset: 3328)
!78 = !DIDerivedType(tag: DW_TAG_member, name: "farZ", scope: !37, file: !1, line: 15, baseType: !8, size: 32, align: 32, offset: 3360)
!79 = !DIDerivedType(tag: DW_TAG_member, name: "totalTime", scope: !37, file: !1, line: 16, baseType: !8, size: 32, align: 32, offset: 3392)
!80 = !DIDerivedType(tag: DW_TAG_member, name: "deltaTime", scope: !37, file: !1, line: 17, baseType: !8, size: 32, align: 32, offset: 3424)
!81 = !DIGlobalVariable(name: "gObjectConstants", linkageName: "\01?gObjectConstants@@3U?$ConstantBuffer@UObjectConstants@@@@A", scope: !0, file: !1, line: 39, type: !82, isLocal: false, isDefinition: true)
!82 = !DICompositeType(tag: DW_TAG_structure_type, name: "ConstantBuffer<ObjectConstants>", file: !1, line: 39, size: 32, align: 32, elements: !2, templateParams: !83)
!83 = !{!84}
!84 = !DITemplateTypeParameter(name: "T", type: !85)
!85 = !DICompositeType(tag: DW_TAG_structure_type, name: "ObjectConstants", file: !1, line: 20, size: 512, align: 32, elements: !86)
!86 = !{!87}
!87 = !DIDerivedType(tag: DW_TAG_member, name: "world", scope: !85, file: !1, line: 22, baseType: !40, size: 512, align: 32)
!88 = !{i32 2, !"Dwarf Version", i32 4}
!89 = !{i32 2, !"Debug Info Version", i32 3}
!90 = !{!"dxcoob 1.8.2502.11 (239921522)"}
!91 = !{!"Assets\5CShaders\5CBasic.hlsl", !"#pragma pack_matrix(row_major)\0D\0A\0D\0Astruct FrameConstants\0D\0A{\0D\0A    float4x4 view;\0D\0A    float4x4 invView;\0D\0A    float4x4 proj;\0D\0A    float4x4 invProj;\0D\0A    float4x4 viewProj;\0D\0A    float4x4 invViewProj;\0D\0A    float4 viewPos;\0D\0A    float2 renderTargetSize;\0D\0A    float2 invRenderTargetSize;\0D\0A    float nearZ;\0D\0A    float farZ;\0D\0A    float totalTime;\0D\0A    float deltaTime;\0D\0A};\0D\0A\0D\0Astruct ObjectConstants\0D\0A{\0D\0A    float4x4 world;\0D\0A};\0D\0A\0D\0Astruct VertexIn\0D\0A{\0D\0A    float3 pos : POSITION;\0D\0A    float3 normal : NORMAL;\0D\0A    float2 uv : UV;\0D\0A};\0D\0A\0D\0Astruct VertexOut\0D\0A{\0D\0A    float4 pos : SV_POSITION;\0D\0A    float3 normal : TEXCOORD0;\0D\0A};\0D\0A\0D\0AConstantBuffer<FrameConstants> gFrameConstants : register(b1);\0D\0AConstantBuffer<ObjectConstants> gObjectConstants : register(b0);\0D\0A\0D\0AVertexOut VS(VertexIn vin)\0D\0A{\0D\0A    VertexOut vout;\0D\0A    vout.pos = mul(float4(vin.pos, 1.0f), gFrameConstants.viewProj);\0D\0A    vout.normal = vin.normal;\0D\0A    return vout;\0D\0A}\0D\0A\0D\0Afloat4 PS(VertexOut vout) : SV_TARGET\0D\0A{\0D\0A    return float4(normalize(vout.normal) * 0.5f + 0.5f, 1.0f);\0D\0A}\0D\0A"}
!92 = !{!"Assets\5CShaders\5CBasic.hlsl"}
!93 = !{!"-E", !"PS", !"-T", !"ps_6_0", !"/Od", !"/Zi", !"/Fo", !"Assets\5CShaders\5CBasic_ps.cso", !"-Qembed_debug"}
!94 = !{i32 1, i32 0}
!95 = !{i32 1, i32 8}
!96 = !{!"ps", i32 6, i32 0}
!97 = !{i32 1, void ()* @PS, !98}
!98 = !{!99}
!99 = !{i32 0, !2, !2}
!100 = !{[9 x i32] [i32 7, i32 4, i32 0, i32 0, i32 0, i32 0, i32 7, i32 7, i32 7]}
!101 = !{void ()* @PS, !"PS", !102, null, !111}
!102 = !{!103, !108, null}
!103 = !{!104, !106}
!104 = !{i32 0, !"SV_Position", i8 9, i8 3, !105, i8 4, i32 1, i8 4, i32 0, i8 0, null}
!105 = !{i32 0}
!106 = !{i32 1, !"TEXCOORD", i8 9, i8 0, !105, i8 2, i32 1, i8 3, i32 1, i8 0, !107}
!107 = !{i32 3, i32 7}
!108 = !{!109}
!109 = !{i32 0, !"SV_Target", i8 9, i8 16, !105, i8 0, i32 1, i8 4, i32 0, i8 0, !110}
!110 = !{i32 3, i32 15}
!111 = !{i32 0, i64 1}
!112 = !DILocation(line: 49, column: 21, scope: !17)
!113 = !DILocalVariable(tag: DW_TAG_arg_variable, name: "vout", arg: 1, scope: !17, file: !1, line: 49, type: !20)
!114 = !DIExpression(DW_OP_bit_piece, 128, 32)
!115 = !DIExpression(DW_OP_bit_piece, 160, 32)
!116 = !DIExpression(DW_OP_bit_piece, 192, 32)
!117 = !DILocation(line: 51, column: 19, scope: !17)
!118 = !DILocation(line: 51, column: 42, scope: !17)
!119 = !DILocation(line: 51, column: 49, scope: !17)
!120 = !DILocation(line: 51, column: 5, scope: !17)
