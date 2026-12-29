if get_option('examples')

subdir('data')

demo_config_data = configuration_data()
demo_config_data.set_quoted('ADAP_METAINFO', appstream_file.full_path())
demo_config_data.set_quoted('ADAP_DEMO_VCS_TAG', '@VCS_TAG@')

demo_config_h = vcs_tag(
  input: configure_file(
    output: 'config.h.in',
    configuration: demo_config_data
  ),
  output: 'config.h'
)

adapta_demo_resources = gnome.compile_resources(
   'adapta-demo-resources',
   'adapta-demo.gresources.xml',

   c_name: 'adap',
   dependencies: appstream_file,
   source_dir: meson.current_build_dir(),
)

adapta_demo_sources = [
  adapta_demo_resources,

  'pages/about/adap-demo-page-about.c',
  'pages/alerts/adap-demo-page-alerts.c',
  'pages/animations/adap-demo-page-animations.c',
  'pages/avatar/adap-demo-page-avatar.c',
  'pages/banners/adap-demo-page-banners.c',
  'pages/bottom-sheets/adap-demo-page-bottom-sheets.c',
  'pages/buttons/adap-demo-page-buttons.c',
  'pages/carousel/adap-demo-page-carousel.c',
  'pages/clamp/adap-demo-page-clamp.c',
  'pages/lists/adap-demo-page-lists.c',
  'pages/multi-layout/adap-demo-page-multi-layout.c',
  'pages/multi-layout/adap-multi-layout-demo-dialog.c',
  'pages/navigation-view/adap-demo-page-navigation-view.c',
  'pages/navigation-view/adap-navigation-view-demo-dialog.c',
  'pages/spinner/adap-demo-page-spinner.c',
  'pages/split-views/adap-demo-page-split-views.c',
  'pages/split-views/adap-navigation-split-view-demo-dialog.c',
  'pages/split-views/adap-overlay-split-view-demo-dialog.c',
  'pages/styles/adap-demo-page-styles.c',
  'pages/styles/adap-style-demo-dialog.c',
  'pages/tab-view/adap-demo-page-tab-view.c',
  'pages/tab-view/adap-tab-view-demo-page.c',
  'pages/tab-view/adap-tab-view-demo-window.c',
  'pages/toasts/adap-demo-page-toasts.c',
  'pages/toggles/adap-demo-page-toggles.c',
  'pages/view-switcher/adap-demo-page-view-switcher.c',
  'pages/view-switcher/adap-view-switcher-demo-dialog.c',
  'pages/welcome/adap-demo-page-welcome.c',
  'pages/wrap-box/adap-demo-page-wrap-box.c',

  'adapta-demo.c',
  'adap-demo-debug-info.c',
  'adap-demo-preferences-dialog.c',
  'adap-demo-sidebar-item.c',
  'adap-demo-window.c',
  demo_config_h,
  libadapta_generated_headers,
]

demo_kwargs = {}
# This results in a warning, that android_exe_type is only available
# starting with meson >= 1.8.0. As there are some jobs running with
# fatal warnings, put this behind a host_machine is android guard too.
if meson.version().version_compare('>= 1.8.0') and host_machine.system() == 'android'
  demo_kwargs += { 'android_exe_type': 'application' }
endif

adapta_demo = executable('adapta-@0@-demo'.format(apiversion),
  adapta_demo_sources,
  dependencies: libadapta_dep,
  install: true,
  kwargs: demo_kwargs
)

endif
