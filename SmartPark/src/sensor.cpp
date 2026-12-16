#include "sensor.h"

Sensor::Sensor(const std::string& typ)
    : typ_(typ),
      status_(true)
{
}
