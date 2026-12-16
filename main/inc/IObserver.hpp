#ifndef MAIN_INC_IOBSERVER_HPP
#define MAIN_INC_IOBSERVER_HPP

#include <variant>

enum class ObservedSignal
{
   GateOpened,
   GateClosed,
   GateOpening,
   GateClosing,
   MqttConnected,
   MqttDisconnected,
   NetworkConnected,
   NetworkDisconnected
};

using ObservedPayload = std::variant<std::monostate, int, float, unsigned>;

class IObserver
{
 public:
   virtual ~IObserver() = default;

   virtual void update(ObservedSignal signal, const ObservedPayload& payload = {}) = 0;
};
#endif /* MAIN_INC_IOBSERVER_HPP */
