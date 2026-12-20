kcmutils_add_qml_kcm(kcm_micorid_horizon)

target_sources(kcm_micorid_horizon PRIVATE
    appearance.cpp
    appearance.h
)

target_compile_definitions(kcm_micorid_horizon PRIVATE
    MICORID_HORIZON_ENGINE_PATH="/usr/share/micorid-horizon/color-engine/horizon_palette.py"
)

target_link_libraries(kcm_micorid_horizon PRIVATE
    Qt6::Core
    Qt6::Quick
    KF6::CoreAddons
    KF6::KCMUtilsQuick
    KF6::I18n
)
