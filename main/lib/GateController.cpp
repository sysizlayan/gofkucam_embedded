#include "GateController.hpp"

GateController::GateController()
  : ActiveObject(GateState::Idle)
{
}

esp_err_t
GateController::initialize()
{
   if (!start("gate_controller")) {
      return ESP_ERR_NO_MEM;
   }
   return post_event(GateEvent::Start) ? ESP_OK : ESP_ERR_TIMEOUT;
}

esp_err_t
GateController::open()
{
   return post_event(GateEvent::Open) ? ESP_OK : ESP_ERR_INVALID_STATE;
}

esp_err_t
GateController::open(unsigned degreesPerSecond)
{
   (void)degreesPerSecond;
   return open();
}

esp_err_t
GateController::close()
{
   return post_event(GateEvent::Close) ? ESP_OK : ESP_ERR_INVALID_STATE;
}

GateState
GateController::target() const
{
   return state();
}

float
GateController::commanded_position() const
{
   return 0.0f;
}

unsigned
GateController::opening_velocity() const
{
   return 0;
}

bool
GateController::mqtt_connected() const
{
   return false;
}

esp_err_t
GateController::last_error() const
{
   return ESP_OK;
}

void
GateController::update(ObservedSignal signal, const ObservedPayload& payload)
{
   (void)signal;
   (void)payload;
}

GateState
GateController::handle_state_event(GateState current, const GateEvent& event)
{
   switch (current) {
      case GateState::Idle:
         switch (event) {
            case GateEvent::Start:
            case GateEvent::Open:
            case GateEvent::Close:
            case GateEvent::MqttChanged:
            case GateEvent::VelocityChanged:
            case GateEvent::Timeout:
               break;
         }
         break;

      case GateState::Open:
         switch (event) {
            case GateEvent::Start:
            case GateEvent::Open:
            case GateEvent::Close:
            case GateEvent::MqttChanged:
            case GateEvent::VelocityChanged:
            case GateEvent::Timeout:
               break;
         }
         break;

      case GateState::Opening:
         switch (event) {
            case GateEvent::Start:
            case GateEvent::Open:
            case GateEvent::Close:
            case GateEvent::MqttChanged:
            case GateEvent::VelocityChanged:
            case GateEvent::Timeout:
               break;
         }
         break;

      case GateState::Closed:
         switch (event) {
            case GateEvent::Start:
            case GateEvent::Open:
            case GateEvent::Close:
            case GateEvent::MqttChanged:
            case GateEvent::VelocityChanged:
            case GateEvent::Timeout:
               break;
         }
         break;

      case GateState::Recovering:
         switch (event) {
            case GateEvent::Start:
            case GateEvent::Open:
            case GateEvent::Close:
            case GateEvent::MqttChanged:
            case GateEvent::VelocityChanged:
            case GateEvent::Timeout:
               break;
         }
         break;
   }
   return current;
}

void
GateController::on_state_enter(GateState state)
{
   switch (state) {
      case GateState::Idle:
      case GateState::Open:
      case GateState::Opening:
      case GateState::Closed:
      case GateState::Recovering:
         break;
   }
}

TickType_t
GateController::event_wait_ticks() const
{
   return portMAX_DELAY;
}

void
GateController::on_timeout()
{
}
