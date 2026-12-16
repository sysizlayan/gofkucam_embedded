#ifndef MAIN_INC_GATECONTROLLER_HPP
#define MAIN_INC_GATECONTROLLER_HPP

#include "ActiveObject.hpp"
#include "IObserver.hpp"
#include "esp_err.h"

enum class GateEvent
{
   Start,
   Open,
   Close,
   MqttChanged,
   VelocityChanged,
   Timeout
};
enum class GateState
{
   Idle,
   Open,
   Opening,
   Closed,
   Recovering
};

class GateController : public ActiveObject<GateEvent, GateState, 16>
  , public IObserver
{
 public:
   GateController();
   ~GateController() override = default;

   esp_err_t initialize();
   esp_err_t open();
   esp_err_t open(unsigned degreesPerSecond);
   esp_err_t close();
   GateState target() const;
   float commanded_position() const;
   unsigned opening_velocity() const;
   bool mqtt_connected() const;
   esp_err_t last_error() const;

   void update(ObservedSignal signal, const ObservedPayload& payload = {}) override;

 protected:
   GateState handle_state_event(GateState state, const GateEvent& event) override;
   void on_state_enter(GateState state) override;
   TickType_t event_wait_ticks() const override;
   void on_timeout() override;
};
#endif /* MAIN_INC_GATECONTROLLER_HPP */
