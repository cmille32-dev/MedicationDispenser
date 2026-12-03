SET(SOURCES ui_HomeScreen.c
    ui_SettingsScreen.c
    ui_WifiSettingsScreen.c
    ui_DateAndTimeSettingsScreen.c
    ui_SecuritySettingsScreen.c
    ui_NotificationsSettingsScreen.c
    ui_SystemOverviewSettingsScreen.c
    ui_ManageMedicationScreen.c
    ui_Medication1Screen.c
    ui_Medication2Screen.c
    ui_Medication3Screen.c
    ui_UniversalPincodeEntryScreen.c
    ui_DispenseMedicationScreen.c
    ui_DispensingStatusScreen.c
    ui_ModifyMedicationScheduleScreen.c
    ui.c
    ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    fonts/ui_font_MontserratSemiBold22.c)

add_library(ui ${SOURCES})
