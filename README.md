# GameUserSettingsEnhanced
Unreal Engine plugin that provides blueprint accessible UGameUserSettings with blueprint variable saving and loading functionality.

The plugin is pretty straight forward. Once added to your projects Plugins folder it should compile and be auto-enabled.

Next in the Content Browser right click then click Blueprint Class and create a new blueprint asset of "GameUserSettingsEnhancedBlueprint" type.

Now within that blueprint add as many blueprint variables as needed that will act as new configuration values that will be properly stored to and loaded from the GameUserSettings.ini file.

Within Project Settings > Engine > General Settings be sure to set "Game User Settings Class" to your new bluperint class.

Now when you call GetGameUserSettings simply cast to your blueprint and get/set your variables freely. Feel free to add getter/setter functions if you want or even add an interface and avoid casting if you like.

All blueprint variable types are supported. This includes arrays, maps, etc.. they will serialize to string safely. Note Objects will only serialize class pointers.

This entirely handles the process of loading, applying, saving, validating, etc.. your blueprint variables the same way C++ would.

In addition to this you can safely execute console variables (CVar) scoped to GameUserSettings using the included SetTypeConsoleVariable (e.g. SetIntConsoleVariable). Scoping is important here as it allows proper inheritance to apply otherwise normal command line set console variables end up having highest global priority preventing features like processing volumes from overriding behavior cleanly. All of this can be safely done from the OnApplyConsoleVariables event allow for type juggling or conditional behavior as needed.

Note after adding your blueprint class to your projects settings you'll want to close the editor, delete your GameUserSettings.ini, then relaunch and you should be good to go. If you don't you'll end up with double settings in the ini file since Unreal Engine cached the previous GameUserSettings class already. You only need to do this once though and you're fine.
