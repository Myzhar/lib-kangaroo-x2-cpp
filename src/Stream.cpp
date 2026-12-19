#include "Stream.hpp"

#include <string.h>
#include <sys/ioctl.h>

#include <iostream>

namespace kx2
{

Stream::Stream() {}

Stream::~Stream() {close();}

bool Stream::openSerialPort(
  const std::string & port_name,
  const LibSerial::BaudRate & baudrate)
{
  close();

  try {
    _serial = std::make_shared<LibSerial::SerialPort>(
      port_name, baudrate, LibSerial::CharacterSize::CHAR_SIZE_8,
      LibSerial::FlowControl::FLOW_CONTROL_NONE,
      LibSerial::Parity::PARITY_NONE, LibSerial::StopBits::STOP_BITS_1);

    if (!_serial->IsOpen()) {_serial->Open(port_name);}
  } catch (const std::exception & ex) {
    // LibSerial throws `OpenFailed`, but also `std::runtime_error` (e.g. when
    // the baud rate cannot be applied): never let them escape.
    std::cerr << "LibSerial open failed: " << ex.what() << std::endl;
    _serial.reset();
    return false;
  }

  return _serial->IsOpen();
}

void Stream::close()
{
  if (!_serial) {
    return;
  }

  try {
    if (_serial->IsOpen()) {
      // LibSerial sets the exclusive mode (TIOCEXCL) on open but does not
      // clear it on close: if the tty stays alive (another fd open on it,
      // virtual/pty ports) every following open fails with EBUSY.
      ioctl(_serial->GetFileDescriptor(), TIOCNXCL);
      _serial->Close();
    }
  } catch (const std::exception & ex) {
    std::cerr << "LibSerial close failed: " << ex.what() << std::endl;
  }
  _serial.reset();
}

ssize_t Stream::writeBuffer(const uint8_t * buffer, size_t lengthOfBuffer)
{
  if (!_serial || !_serial->IsOpen()) {
    return -1;
  }

  try {
    LibSerial::DataBuffer dataBuffer(buffer, buffer + lengthOfBuffer);
    _serial->Write(dataBuffer);
  } catch (const std::exception & ex) {
    // e.g. USB adapter unplugged: report the failure instead of terminating
    // the whole process with an uncaught exception.
    std::cerr << "LibSerial write failed: " << ex.what() << std::endl;
    return -1;
  }

  return static_cast<ssize_t>(lengthOfBuffer);
}

bool Stream::readByte(uint8_t & data)
{
  if (!_serial || !_serial->IsOpen()) {
    return false;
  }

  try {
    _serial->ReadByte(data, READ_TIMEOUT_MSEC);
  } catch (const LibSerial::ReadTimeout &) {
    // A timeout is a normal condition while waiting for a reply: the caller
    // handles retries and timeouts, so do not flood the console here.
    return false;
  } catch (const std::exception & ex) {
    std::cerr << "LibSerial read failed: " << ex.what() << std::endl;
    return false;
  }

  return true;
}

}  // namespace kx2
