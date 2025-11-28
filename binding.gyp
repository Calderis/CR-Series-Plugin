{
  "targets": [
    {
      "target_name": "instruments",
      "sources": [
        "src/connectors/instruments.cpp"
      ],
      "include_dirs": [
        "<!(node -e \"require('nan')\")"
      ],
      "cflags!": [ "-fno-exceptions" ],
      "cflags_cc!": [ "-fno-exceptions" ],
      "conditions": [
        ["OS=='mac'", {
          "xcode_settings": {
            "GCC_ENABLE_CPP_EXCEPTIONS": "YES"
          },
          "link_settings": {
            "libraries": [
              "-F<(module_root_dir)/Frameworks/",
              "-framework i1Pro"
            ]
          }
        }],
        ["OS=='win'", {
          "copies": [
            {
              "destination": "build\\Release",
              "files": [
                "lib\\windows\\x64\\i1Pro64.dll"
              ]
            }
          ],
          "link_settings": {
            "libraries": [ "i1Pro64.lib" ],
            "library_dirs": [ "lib\\windows\\x64" ]
          }
        }]
      ]
    }
  ]
}
