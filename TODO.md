1. Clean up asset storage from asset pool if it fails to load
2. Fix asset converter to put parent nodes before children
3. Switch to using per frame UploadContext
4. Implement antialaising since I gutted MSAA with the switch to deferred
5. Specular IBL
6. ImGUI to tweak params for project in real time (was trying not to use third party libraries, but I'm under time constraints)
7. Exposure

For demo:
Should be able to tweak camera pos/orientation, head pos/orientation/scale, SSSS parameters, point light position/color, head selection, environment selection (or off), shadows enabled/disabled 
