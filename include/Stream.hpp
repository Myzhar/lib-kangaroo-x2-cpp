#ifndef STREAM_HPP
#define STREAM_HPP

#include "SerialPort.h"

#include <sys/types.h>

#include <memory>
#include <string>

#include "types.hpp"

namespace kx2
{
class Stream
{
private:
  /* data */

public:
  Stream();
  ~Stream();

  bool openSerialPort(
    const std::string & port_name,
    const LibSerial::BaudRate & baudrate = LibSerial::BaudRate::BAUD_115200);
  void close();

  /// @brief Write a buffer to the serial port
  /// @return the number of bytes written, or -1 on error (port not open, I/O error)
  ssize_t writeBuffer(const uint8_t * buffer, size_t lengthOfBuffer);

  /// @brief Read a single byte, waiting at most READ_TIMEOUT_MSEC
  /// @return false on timeout or error
  bool readByte(uint8_t & data);

  static constexpr size_t READ_TIMEOUT_MSEC = 25;

protected:

private:
  std::shared_ptr<LibSerial::SerialPort> _serial;
};

}  // namespace kx2

#endif  // STREAM_HPP
