# Diamond OFX roadmap

## v0.08 · GPU rendering and image validation

The package still has 48 filters and four transitions. This update moves the main rendering work for camera motion, defocus, glare, rays and bloom to OpenCL. See the [GPU guide](GPU.md) for the affected stages, fallback rules and measurements.

- [x] Compare accelerated and CPU renders on synthetic RGB and RGBA frames, including straight and premultiplied alpha.
- [x] Verify animated parameters, partial render windows and cancellation in the OpenFX test host.
- [ ] Check a saved v0.07.2 project in VEGAS Pro 23 Steam, including keyframes, undo and a fresh reopen.
- [ ] Compare preview and final exports at 1080p and 4K with the same source, render scale and color settings. Check bright edges over a transparent background.
- [ ] Test Resolve Free and Studio separately in Edit, Color and Fusion. Record the exact versions and supported contexts before claiming compatibility.

## Recovered plan · November 2026

The original planning notes below are in Portuguese. Their version numbers are historical targets. Some work landed early, including the v0.11 lighting group in v0.06 and much of the v0.13 group in v0.07. Use the [current catalog](../README.md#effects) for availability. Audio, Adobe integration and additional operating systems remain proposals.

### v0.04–v0.10 · VEGAS e DaVinci Resolve

**v0.04 · Dez efeitos para edição**

`D_VHSDamage`, `D_FilmBurn`, `D_DistortRGB`, `D_WarpFishEye`, `D_WarpWaves`, `D_Glare`, `D_Glint`, `D_Streaks`, `D_HalfTone`, `D_BleachBypass`.

Primeiro lote de dez. Validar a v0.03 e preservar os IDs, os controles e os projetos salvos do VEGAS.

**v0.05 · Primeiras transições**

`D_Dissolve`, `D_DissolveGlow`, `D_DissolveShake`, `D_SwishPan`.

Adicionar o contexto de transição OpenFX. Conferir ordem dos dois clipes, extremos de 0% e 100%, transparência e render fora de ordem.

**v0.06 · Prévia no DaVinci Resolve**

Experimentar o bundle Win64 no Resolve Free e Studio. Mapear diferenças entre Edit, Color e Fusion. Publicar o resultado por edição e página.

**v0.08 · Validação de imagem e tempo**

Checar keyframes, alpha, formatos RGB/RGBA suportados, espaço de cor, escala de preview e exportação em 1080p e 4K.

**v0.10 · Primeira versão com dois editores**

VEGAS Pro 23 Steam e Resolve no Windows x64, conforme a matriz testada. Incluir guia de instalação, clipes de teste e checksums.

### v0.11–v0.29 · Luz, filme, cor e movimento

**v0.11 · Luz e brilho**

`D_GlowAura`, `D_GlowDarks`, `D_GlowDist`, `D_GlowEdges`, `D_GlowNoise`, `D_GlowOrthicon`, `D_GlowRainbow`, `D_GlowRings`, `D_UltraGlow`, `D_EdgeRays`.

**v0.13 · Óptica e luz de cena**

`D_GlintRainbow`, `D_BokehLights`, `D_DropShadow`, `D_Flashbulbs`, `D_Light3D`, `D_SpotLight`, `D_Hotspots`, `D_Halation`.

Separar a halation do D_FilmEffect em um efeito com controles próprios.

**v0.15 · Filme, grão e fita**

`D_FilmDamage`, `D_Vignette`, `D_Grain`, `D_GrainStatic`, `D_UltraGrain`, `D_Diffuse`, `D_VintageColor2Strip`, `D_VintageColor3Strip`, `D_TVDamage`, `D_JpegDamage`.

**v0.17 · Paletas e controles de cor**

`D_DuoTone`, `D_Gamma`, `D_HueSatBright`, `D_Invert`, `D_Monochrome`, `D_MultiTone`, `D_QuadTone`, `D_Threshold`, `D_Tint`, `D_TriTone`.

**v0.19 · Desfoque e foco**

`D_AdvancedDefocus`, `D_Blur`, `D_BlurChannels`, `D_BlurChroma`, `D_BlurDirectional`, `D_DefocusPrism`, `D_EdgeAwareBlur`, `D_EdgeBlur`, `D_FreeLens`, `D_SoftFocus`.

**v0.21 · Distorção e enquadramento**

`D_Distort`, `D_DistortBlur`, `D_DistortChroma`, `D_InfiniteZoom`, `D_ParallaxStrips`, `D_PrismLens`, `D_StretchFrameEdges`, `D_WarpCornerPin`, `D_WarpPerspective`, `D_WarpTransform`.

**v0.23 · Dissolves para luz e lente**

`D_DissolveBlur`, `D_DissolveDefocus`, `D_DissolveDiffuse`, `D_DissolveEdgeRays`, `D_DissolveFlashbulbs`, `D_DissolveGlare`, `D_DissolveGlint`, `D_DissolveGlintRainbow`, `D_DissolveLensFlare`, `D_DissolveRays`.

**v0.25 · Organização de controles e presets**

Padronizar controles compartilhados. Criar presets e exemplos próprios. Medir o tempo de preview e exportação antes de otimizar.

**v0.27 · Wipes geométricos**

`D_WipeChecker`, `D_WipeCircle`, `D_WipeClock`, `D_WipeDots`, `D_WipeDoubleWedge`, `D_WipeFourWedges`, `D_WipeLine`, `D_WipeRectangle`, `D_WipeStar`, `D_WipeStripes`.

**v0.29 · Desempenho em 4K**

Reduzir cópias de buffers e custo das amostras nos efeitos mais pesados. Comparar qualidade e tempo de render com a versão anterior.

### v0.30–v0.49 · Estilização, composição e geradores

**v0.30 · Pintura, traço e impressão**

`D_AutoPaint`, `D_BrushChalk`, `D_BrushOil`, `D_Cartoon`, `D_CartoonPaint`, `D_Crosshatch`, `D_Etching`, `D_HalfToneColor`, `D_HalfToneRings`, `D_Sketch`.

**v0.32 · Bordas e relevo**

`D_EdgeColorize`, `D_EdgeDetect`, `D_EdgeDetectDouble`, `D_EdgesInDirection`, `D_Emboss`, `D_EmbossDistort`, `D_EmbossGlass`, `D_EmbossShiny`, `D_ScanLines`, `D_ScanLinesMono`.

**v0.34 · Mosaico e caleidoscópio**

`D_FlysEyeCircles`, `D_FlysEyeHex`, `D_FlysEyeRect`, `D_KaleidoDiamonds`, `D_KaleidoOct`, `D_KaleidoSquares`, `D_KaleidoTriangles`, `D_KaleidoPolar`, `D_KaleidoRadial`, `D_TileScramble`.

**v0.36 · Cartazes, texturas e imagem abstrata**

`D_BandPass`, `D_ColorFuse`, `D_DogVision`, `D_Grunge`, `D_Mosaic`, `D_Posterize`, `D_PseudoColor`, `D_PsykoBlobs`, `D_RomanTile`, `D_Solarize`.

**v0.38 · Máscaras e composição**

`D_ChannelSwitcher`, `D_ClampChroma`, `D_Convolve`, `D_ConvolveComp`, `D_EdgeFlash`, `D_Layer`, `D_MathOps`, `D_MatteOps`, `D_MatteOpsComp`, `D_RackDfComp`.

Adicionar entradas opcionais e validar alinhamento, premultiplicação e resolução das fontes.

**v0.40 · Gradientes e nuvens**

`D_Clouds`, `D_CloudsColorSmooth`, `D_CloudsMultColor`, `D_CloudsPerspective`, `D_CloudsPsyko`, `D_CloudsVortex`, `D_Gradient`, `D_GradientMulti`, `D_GradientRadial`, `D_Grid`.

**v0.42 · Texturas procedurais**

`D_TextureCells`, `D_TextureChromaSpiral`, `D_TextureFlux`, `D_TextureFolded`, `D_TextureLoops`, `D_TextureMicro`, `D_TextureMoire`, `D_TextureNeurons`, `D_TextureNoiseEmboss`, `D_TextureNoisePaint`.

**v0.44 · Texturas, formas e partículas**

`D_Dust`, `D_Shape`, `D_Sparkles`, `D_SparklesColor`, `D_TexturePlasma`, `D_TextureRidges`, `D_TextureSpots`, `D_TextureTiles`, `D_TextureWeave`, `D_PsykoStripes`.

**v0.46 · Geradores de luz e cena**

`D_Aurora`, `D_Caustics`, `D_LaserBeam`, `D_Luna`, `D_MuzzleFlash`, `D_NightSky`, `D_Zap`, `D_ZapFrom`, `D_ZapTo`.

Validar geradores em hosts que oferecem esse contexto e definir como combinar o resultado com o clipe.

**v0.48 · Fusion, Nuke e Natron**

Testar o bundle OFX onde o host oferecer os contextos necessários. Registrar filtros, geradores e transições separadamente.

**v0.49 · Primeiro build fora do Windows**

Preparar build reproduzível para macOS Apple Silicon. Validar Resolve nesse sistema. Linux x64 entra quando houver um host e uma máquina de teste.

### v0.50–v0.69 · Tempo, restauração, profundidade e Adobe

**v0.50 · Acesso a quadros vizinhos**

Adicionar acesso temporal previsível. Testar salto na timeline, render paralelo, bordas do clipe e consumo de memória.

**v0.52 · Rastros e distorção temporal**

`D_Feedback`, `D_FeedbackBubble`, `D_FeedbackDistort`, `D_JitterFrames`, `D_TimeAverage`, `D_TimeDisplace`, `D_TimeSlice`, `D_TimeWarpRGB`, `D_Trails`, `D_TrailsDiffuse`.

**v0.54 · Retime, edição e reparo de quadros**

`D_CutToDissolve`, `D_DeinterlaceAuto`, `D_FieldRemove`, `D_FreezeFrame`, `D_GetFrame`, `D_MotionDetect`, `D_RandomEdits`, `D_RepairFrames`, `D_Retime`, `D_ReverseClip`.

**v0.56 · Flicker e variação entre quadros**

`D_Flicker`, `D_FlickerMatch`, `D_FlickerMatchColor`, `D_FlickerMatchMatte`, `D_FlickerMchMatteColor`, `D_FlickerRemove`, `D_FlickerRemoveColor`, `D_FlickerRemoveMatte`, `D_FlickerRmMatteColor`, `D_ReverseEdits`.

**v0.58 · Restauração e finalização**

`D_Beauty`, `D_BlurMotion`, `D_Deband`, `D_GrainRemove`, `D_Median`, `D_NearestColor`, `D_OCIOTransform`, `D_Sharpen`, `D_ShowBadColors`, `D_PixelMosh`.

Documentar as diferenças de espaço de cor e a necessidade de quadros vizinhos no preview.

**v0.60 · Composição com profundidade**

`D_ZBlur`, `D_ZComp`, `D_ZConvolve`, `D_ZDefocus`, `D_ZFogExponential`, `D_ZFogLinear`, `D_ZGlow`, `D_Zebrafy`, `D_ZebrafyColor`.

Definir a entrada Z-depth, seu intervalo e a resposta com mapas de profundidade sintéticos.

**v0.62 · Premiere Pro em prévia**

Criar integração própria com o SDK Adobe. Portar D_Shake e depois D_Glow e D_DigitalDamage. Comparar os resultados com o OFX e validar projetos salvos.

**v0.64 · Warps e animação**

`D_WarpBubble`, `D_WarpBubble2`, `D_WarpChroma`, `D_WarpDrops`, `D_WarpMagnify`, `D_WarpPolar`, `D_WarpPuddle`, `D_WarpPuff`, `D_WarpRepeat`, `D_WarpVortex`.

**v0.66 · Distorção e rastreamento**

`D_WarpWaves2`, `D_LensFlareAutoTrack`, `D_StripSlide`.

Criar rastreamento próprio, com correção manual e persistência dos pontos. O trabalho também serve de base para a transição com rastreamento.

**v0.69 · Desempenho e Adobe**

Perfilar os maiores gargalos e aplicar SIMD ou paralelismo onde houver ganho. Avaliar GPU com comparação de qualidade e fallback CPU. Testar After Effects separadamente.

### v0.70–v0.89 · Transições e expansão de plataformas

**v0.70 · Dissolves estilizados**

`D_DissolveAutoPaint`, `D_DissolveBubble`, `D_DissolveDigitalDamage`, `D_DissolveDistort`, `D_DissolveFilm`, `D_DissolveLightLeak`, `D_DissolveLuma`, `D_DissolvePixelMosh`, `D_DissolvePixelSort`, `D_DissolvePuddle`.

**v0.72 · Dissolves de textura e energia**

`D_DissolveSpeckle`, `D_DissolveStatic`, `D_DissolveTiles`, `D_DissolveUltraGlow`, `D_DissolveVortex`, `D_DissolveWaves`, `D_DissolveZap`.

**v0.74 · Wipes orgânicos**

`D_WipeBlobs`, `D_WipeBubble`, `D_WipeCells`, `D_WipeClouds`, `D_WipeDiffuse`, `D_WipeFlux`, `D_WipeMoire`, `D_WipePixelate`, `D_WipePlasma`, `D_WipePointalize`.

**v0.76 · Wipes de padrão e fita**

`D_WipeRings`, `D_WipeTiles`, `D_WipeWeave`, `D_WipeWedge`, `D_FilmBurnTransition`, `D_FilmRoll`, `D_FlutterCut`, `D_TVChannelChange`.

**v0.78 · Transições de câmera e movimento**

`D_CardFlip`, `D_HyperPull`, `D_HyperPush`, `D_MochaWhip`, `D_ParallaxStripsTransition`, `D_StripSlideTransition`, `D_Swish3D`, `D_WhipLash`.

Planejar nome próprio para a transição equivalente a MochaWhip e usar rastreamento independente.

**v0.82 · Portes e suporte**

Ampliar o pacote Adobe com base no uso. Verificar builds e instaladores por arquitetura. Final Cut Pro fica como estudo separado com FxPlug.

**v0.86 · Compatibilidade de projetos**

Testar a abertura de projetos antigos e de sessões salvas com os novos controles. Validar presets, undo/redo e atualização ou rollback do bundle.

**v0.89 · Revisão do catálogo**

Cruzar os 297 efeitos, geradores e transições com o inventário, revisar demos e confirmar quais contextos funcionam em cada editor.

### v0.90–v0.99 · Builders e preparação para 1.0

**v0.90 · Estrutura do Builder**

Definir grafo de efeitos e presets com versão. Planejar publicação de controles, undo/redo, cache e migração de projetos.

**v0.94 · Validação antes dos Builders**

Executar testes de regressão em todo o pacote, validar exportação longa e revisar os fluxos de instalação, atualização e remoção.

**v0.97 · Congelamento dos efeitos e transições**

Estabilizar IDs e presets, revisar documentação e comparar desempenho entre plataformas e hosts suportados.

**v0.98 · Effect Builder**

`D_Effect`.

Montar um grafo de efeitos próprios, publicar controles e salvar/reabrir a cadeia como preset. Validar cache, alfa e render determinístico.

**v0.99 · Transition Builder e candidato à v1.0**

`D_Transition`.

Montar transições próprias com dois clipes e progresso do host. Validar extremos, presets, projetos antigos e a matriz de hosts antes de considerar a v1.0.

### Editores e plataformas

- **VEGAS Pro 23 Steam** — Referência desde v0.04. Validar filtros, geradores e transições conforme o pacote crescer.
- **DaVinci Resolve** — Prévia Win64 na v0.06. Meta de suporte na v0.10 após testar Free e Studio por página.
- **Fusion · Nuke · Natron** — Validar na v0.48 por host e contexto OFX.
- **Premiere Pro · After Effects** — Adaptador Adobe em prévia na v0.62. Testar After Effects na v0.69 e ampliar o conjunto na v0.82.
- **macOS · Linux** — macOS Apple Silicon a partir da v0.49. Linux x64 quando houver ambiente e validação.
- **Diamond Audio** — Trilha VST3 independente a partir da fase v0.50–v0.69. Começar com D_Radio no REAPER e validar automação, latência, mono/estéreo e retomada do estado.
