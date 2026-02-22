#pragma once

#include <string>
#include <flutter/encodable_value.h>
#include <iostream>

struct WindowConfiguration {
  std::string arguments;
  bool hidden_at_launch = false;
  double x = 10.0;
  double y = 10.0;
  double width = 800.0;
  double height = 600.0;
  bool has_position = false;
  bool has_size = false;

  static WindowConfiguration FromEncodableMap(
      const flutter::EncodableMap* map) {
    WindowConfiguration config;

    if (!map) return config;

    try {
      auto it = map->find(flutter::EncodableValue("arguments"));
      if (it != map->end()) {
        config.arguments = std::get<std::string>(it->second);
      }

      it = map->find(flutter::EncodableValue("hiddenAtLaunch"));
      if (it != map->end()) {
        config.hidden_at_launch = std::get<bool>(it->second);
      }

      it = map->find(flutter::EncodableValue("x"));
      if (it != map->end()) {
        config.x = std::get<double>(it->second);
        config.has_position = true;
      }
      it = map->find(flutter::EncodableValue("y"));
      if (it != map->end()) {
        config.y = std::get<double>(it->second);
      }

      it = map->find(flutter::EncodableValue("width"));
      if (it != map->end()) {
        config.width = std::get<double>(it->second);
        config.has_size = true;
      }
      it = map->find(flutter::EncodableValue("height"));
      if (it != map->end()) {
        config.height = std::get<double>(it->second);
      }
    } catch (const std::exception& e) {
      std::cerr << "Failed to parse WindowConfiguration: " << e.what()
                << std::endl;
    }

    return config;
  }
};