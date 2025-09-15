#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <std_msgs/msg/int16.hpp>
#include <cmath>

extern "C" {
  #include "actuator_motor/DEV_Config.h"
  #include "actuator_motor/motor_driver.h"
  #include "actuator_motor/pins.h"
}

class MotorNode : public rclcpp::Node {
public:
  MotorNode()
  : Node("motor_node_quad"),
    motorA_{MOTOR_A_IN1, MOTOR_A_IN2, MOTOR_A_EN},
    motorB_{MOTOR_B_IN1, MOTOR_B_IN2, MOTOR_B_EN},
    motorC_{MOTOR_C_IN1, MOTOR_C_IN2, MOTOR_C_EN},
    motorD_{MOTOR_D_IN1, MOTOR_D_IN2, MOTOR_D_EN}
  {
    // Parámetros
    declare_parameter<int>("max_pwm", 100);          // 0..100 (driver)
    declare_parameter<double>("vmax", 1.0);          // m/s al 100%
    declare_parameter<bool>("use_sw_pwm", true);     // true si compilaste con USE_SW_PWM=1

    get_parameter("max_pwm", max_pwm_);
    get_parameter("vmax", vmax_);
    get_parameter("use_sw_pwm", use_sw_pwm_);

    if (max_pwm_ < 1) max_pwm_ = 1;
    if (max_pwm_ > 100) max_pwm_ = 100;

    if (DEV_ModuleInit() != 0) {
      RCLCPP_FATAL(get_logger(), "DEV_ModuleInit() falló");
      throw std::runtime_error("HW init failed");
    }

    // Inicializar los cuatro motores
    L298N_MotorInit(&motorA_, use_sw_pwm_ ? 1 : 0);
    L298N_MotorInit(&motorB_, use_sw_pwm_ ? 1 : 0);
    L298N_MotorInit(&motorC_, use_sw_pwm_ ? 1 : 0);
    L298N_MotorInit(&motorD_, use_sw_pwm_ ? 1 : 0);

    // Suscripciones para Motor A
    sub_twistA_ = create_subscription<geometry_msgs::msg::Twist>(
      "cmd_velA", rclcpp::QoS(10),
      [this](geometry_msgs::msg::Twist::SharedPtr msg) { onTwistA(*msg); });

    sub_pwmA_ = create_subscription<std_msgs::msg::Int16>(
      "motor_pwmA", rclcpp::QoS(10),
      [this](std_msgs::msg::Int16::SharedPtr m) { setPwmSignedA(m->data); });

    // Suscripciones para Motor B
    sub_twistB_ = create_subscription<geometry_msgs::msg::Twist>(
      "cmd_velB", rclcpp::QoS(10),
      [this](geometry_msgs::msg::Twist::SharedPtr msg) { onTwistB(*msg); });

    sub_pwmB_ = create_subscription<std_msgs::msg::Int16>(
      "motor_pwmB", rclcpp::QoS(10),
      [this](std_msgs::msg::Int16::SharedPtr m) { setPwmSignedB(m->data); });

    // Suscripciones para Motor C
    sub_twistC_ = create_subscription<geometry_msgs::msg::Twist>(
      "cmd_velC", rclcpp::QoS(10),
      [this](geometry_msgs::msg::Twist::SharedPtr msg) { onTwistC(*msg); });

    sub_pwmC_ = create_subscription<std_msgs::msg::Int16>(
      "motor_pwmC", rclcpp::QoS(10),
      [this](std_msgs::msg::Int16::SharedPtr m) { setPwmSignedC(m->data); });

    // Suscripciones para Motor D
    sub_twistD_ = create_subscription<geometry_msgs::msg::Twist>(
      "cmd_velD", rclcpp::QoS(10),
      [this](geometry_msgs::msg::Twist::SharedPtr msg) { onTwistD(*msg); });

    sub_pwmD_ = create_subscription<std_msgs::msg::Int16>(
      "motor_pwmD", rclcpp::QoS(10),
      [this](std_msgs::msg::Int16::SharedPtr m) { setPwmSignedD(m->data); });
  }

  ~MotorNode() override {
    L298N_MotorStop(&motorA_);
    L298N_MotorStop(&motorB_);
    L298N_MotorStop(&motorC_);
    L298N_MotorStop(&motorD_);
    DEV_ModuleExit();
  }

private:
  // Funciones para Motor A
  void onTwistA(const geometry_msgs::msg::Twist & t) {
    const double v = t.linear.x;
    const double EPS = 1e-4;

    if (std::abs(v) <= EPS) {
      L298N_MotorSetSpeed(&motorA_, 0);
      L298N_MotorBrake(&motorA_);   // freno activo
      return;
    }

    const int dir = (v > 0.0) ? 1 : 0;
    int pwm = mapToPwm(std::abs(v));

    // Deadband (0..100)
    const int MIN_START = 30;       // calibra 20–40
    if (pwm > 0 && pwm < MIN_START) pwm = MIN_START;

    L298N_MotorSetDirection(&motorA_, dir);
    L298N_MotorSetSpeed(&motorA_, pwm);
  }

  void setPwmSignedA(int pwm_signed) {
    // pwm_signed ∈ [-max_pwm_, max_pwm_]
    const int dir = (pwm_signed >= 0) ? 1 : 0;
    int pwm = std::abs(pwm_signed);
    if (pwm > max_pwm_) pwm = max_pwm_;
    L298N_MotorSetDirection(&motorA_, dir);
    L298N_MotorSetSpeed(&motorA_, pwm);
  }

  // Funciones para Motor B
  void onTwistB(const geometry_msgs::msg::Twist & t) {
    const double v = t.linear.x;
    const double EPS = 1e-4;

    if (std::abs(v) <= EPS) {
      L298N_MotorSetSpeed(&motorB_, 0);
      L298N_MotorBrake(&motorB_);   // freno activo
      return;
    }

    const int dir = (v > 0.0) ? 1 : 0;
    int pwm = mapToPwm(std::abs(v));

    // Deadband (0..100)
    const int MIN_START = 30;       // calibra 20–40
    if (pwm > 0 && pwm < MIN_START) pwm = MIN_START;

    L298N_MotorSetDirection(&motorB_, dir);
    L298N_MotorSetSpeed(&motorB_, pwm);
  }

  void setPwmSignedB(int pwm_signed) {
    // pwm_signed ∈ [-max_pwm_, max_pwm_]
    const int dir = (pwm_signed >= 0) ? 1 : 0;
    int pwm = std::abs(pwm_signed);
    if (pwm > max_pwm_) pwm = max_pwm_;
    L298N_MotorSetDirection(&motorB_, dir);
    L298N_MotorSetSpeed(&motorB_, pwm);
  }

  // Funciones para Motor C
  void onTwistC(const geometry_msgs::msg::Twist & t) {
    const double v = t.linear.x;
    const double EPS = 1e-4;

    if (std::abs(v) <= EPS) {
      L298N_MotorSetSpeed(&motorC_, 0);
      L298N_MotorBrake(&motorC_);   // freno activo
      return;
    }

    const int dir = (v > 0.0) ? 1 : 0;
    int pwm = mapToPwm(std::abs(v));

    // Deadband (0..100)
    const int MIN_START = 30;       // calibra 20–40
    if (pwm > 0 && pwm < MIN_START) pwm = MIN_START;

    L298N_MotorSetDirection(&motorC_, dir);
    L298N_MotorSetSpeed(&motorC_, pwm);
  }

  void setPwmSignedC(int pwm_signed) {
    // pwm_signed ∈ [-max_pwm_, max_pwm_]
    const int dir = (pwm_signed >= 0) ? 1 : 0;
    int pwm = std::abs(pwm_signed);
    if (pwm > max_pwm_) pwm = max_pwm_;
    L298N_MotorSetDirection(&motorC_, dir);
    L298N_MotorSetSpeed(&motorC_, pwm);
  }

  // Funciones para Motor D
  void onTwistD(const geometry_msgs::msg::Twist & t) {
    const double v = t.linear.x;
    const double EPS = 1e-4;

    if (std::abs(v) <= EPS) {
      L298N_MotorSetSpeed(&motorD_, 0);
      L298N_MotorBrake(&motorD_);   // freno activo
      return;
    }

    const int dir = (v > 0.0) ? 1 : 0;
    int pwm = mapToPwm(std::abs(v));

    // Deadband (0..100)
    const int MIN_START = 30;       // calibra 20–40
    if (pwm > 0 && pwm < MIN_START) pwm = MIN_START;

    L298N_MotorSetDirection(&motorD_, dir);
    L298N_MotorSetSpeed(&motorD_, pwm);
  }

  void setPwmSignedD(int pwm_signed) {
    // pwm_signed ∈ [-max_pwm_, max_pwm_]
    const int dir = (pwm_signed >= 0) ? 1 : 0;
    int pwm = std::abs(pwm_signed);
    if (pwm > max_pwm_) pwm = max_pwm_;
    L298N_MotorSetDirection(&motorD_, dir);
    L298N_MotorSetSpeed(&motorD_, pwm);
  }

  int mapToPwm(double v_abs) const {
    if (v_abs < 0) v_abs = 0;
    if (v_abs > vmax_) v_abs = vmax_;
    // escala lineal a [0..max_pwm_] y el driver lo interpreta como 0..100
    return static_cast<int>((v_abs / vmax_) * max_pwm_);
  }

  L298NMotorPins motorA_;
  L298NMotorPins motorB_;
  L298NMotorPins motorC_;
  L298NMotorPins motorD_;
  
  // Suscripciones para Motor A
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_twistA_;
  rclcpp::Subscription<std_msgs::msg::Int16>::SharedPtr sub_pwmA_;
  
  // Suscripciones para Motor B
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_twistB_;
  rclcpp::Subscription<std_msgs::msg::Int16>::SharedPtr sub_pwmB_;
  
  // Suscripciones para Motor C
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_twistC_;
  rclcpp::Subscription<std_msgs::msg::Int16>::SharedPtr sub_pwmC_;
  
  // Suscripciones para Motor D
  rclcpp::Subscription<geometry_msgs::msg::Twist>::SharedPtr sub_twistD_;
  rclcpp::Subscription<std_msgs::msg::Int16>::SharedPtr sub_pwmD_;
  
  int max_pwm_{100};         // ahora 0..100
  double vmax_{1.0};
  bool use_sw_pwm_{true};
};

int main(int argc, char ** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MotorNode>());
  rclcpp::shutdown();
  return 0;
}
