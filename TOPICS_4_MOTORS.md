# Control de 4 Motores - Tópicos ROS 2

## Configuración de Hardware

Tu proyecto ahora soporta **2 drivers L298N** con **4 motores independientes**:

### Driver L298N #1 (Motores A y B):
- **Motor A**: ENA=GPIO27, IN1=GPIO26, IN2=GPIO19
- **Motor B**: ENB=GPIO25, IN3=GPIO23, IN4=GPIO24

### Driver L298N #2 (Motores C y D):
- **Motor C**: ENC=GPIO21, IN1=GPIO16, IN2=GPIO20
- **Motor D**: END=GPIO13, IN3=GPIO5, IN4=GPIO6

## Tópicos Disponibles

### Control de Velocidad (geometry_msgs/Twist):
- `/cmd_velA` - Control de velocidad Motor A
- `/cmd_velB` - Control de velocidad Motor B  
- `/cmd_velC` - Control de velocidad Motor C
- `/cmd_velD` - Control de velocidad Motor D

### Control PWM Directo (std_msgs/Int16):
- `/motor_pwmA` - PWM directo Motor A (-100 a +100)
- `/motor_pwmB` - PWM directo Motor B (-100 a +100)
- `/motor_pwmC` - PWM directo Motor C (-100 a +100)
- `/motor_pwmD` - PWM directo Motor D (-100 a +100)

## Ejemplos de Uso

### 1. Ejecutar el nodo:
```bash
source install/setup.bash
ros2 run actuator_motor motor_node
```

### 2. Control por velocidad:
```bash
# Motor A hacia adelante
ros2 topic pub /cmd_velA geometry_msgs/msg/Twist "{linear: {x: 0.5, y: 0.0, z: 0.0}}"

# Motor B hacia atrás
ros2 topic pub /cmd_velB geometry_msgs/msg/Twist "{linear: {x: -0.3, y: 0.0, z: 0.0}}"

# Motor C al 80% hacia adelante
ros2 topic pub /cmd_velC geometry_msgs/msg/Twist "{linear: {x: 0.8, y: 0.0, z: 0.0}}"

# Motor D al 60% hacia atrás
ros2 topic pub /cmd_velD geometry_msgs/msg/Twist "{linear: {x: -0.6, y: 0.0, z: 0.0}}"
```

### 3. Control PWM directo:
```bash
# Motor A al 70% hacia adelante
ros2 topic pub /motor_pwmA std_msgs/msg/Int16 "{data: 70}"

# Motor B al 50% hacia atrás
ros2 topic pub /motor_pwmB std_msgs/msg/Int16 "{data: -50}"

# Motor C al 90% hacia adelante
ros2 topic pub /motor_pwmC std_msgs/msg/Int16 "{data: 90}"

# Motor D al 40% hacia atrás
ros2 topic pub /motor_pwmD std_msgs/msg/Int16 "{data: -40}"
```

### 4. Parar todos los motores:
```bash
ros2 topic pub /cmd_velA geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}}"
ros2 topic pub /cmd_velB geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}}"
ros2 topic pub /cmd_velC geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}}"
ros2 topic pub /cmd_velD geometry_msgs/msg/Twist "{linear: {x: 0.0, y: 0.0, z: 0.0}}"
```

### 5. Control con teleop_twist_keyboard:
```bash
# Terminal 1: Nodo de motores
ros2 run actuator_motor motor_node

# Terminal 2: Control Motor A
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args --remap cmd_vel:=cmd_velA

# Terminal 3: Control Motor B
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args --remap cmd_vel:=cmd_velB

# Terminal 4: Control Motor C
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args --remap cmd_vel:=cmd_velC

# Terminal 5: Control Motor D
ros2 run teleop_twist_keyboard teleop_twist_keyboard --ros-args --remap cmd_vel:=cmd_velD
```

## Monitoreo

```bash
# Ver todos los tópicos
ros2 topic list

# Monitorear tópicos en tiempo real
ros2 topic echo /cmd_velA
ros2 topic echo /cmd_velB
ros2 topic echo /cmd_velC
ros2 topic echo /cmd_velD

# Ver información del nodo
ros2 node info /motor_node_quad
```

## Parámetros Configurables

```bash
# Configurar velocidad máxima
ros2 param set /motor_node_quad vmax 2.0

# Configurar PWM máximo
ros2 param set /motor_node_quad max_pwm 80

# Habilitar PWM software
ros2 param set /motor_node_quad use_sw_pwm true

# Ver parámetros actuales
ros2 param list /motor_node_quad
```

## Casos de Uso

### Robot de 4 Ruedas (Mecanum):
- Motor A: Rueda delantera izquierda
- Motor B: Rueda trasera izquierda  
- Motor C: Rueda delantera derecha
- Motor D: Rueda trasera derecha

### Robot Diferencial + Actuadores:
- Motor A: Rueda izquierda
- Motor B: Rueda derecha
- Motor C: Actuador lineal 1
- Motor D: Actuador lineal 2

### Sistema de Manipulación:
- Motor A: Eje X
- Motor B: Eje Y
- Motor C: Eje Z
- Motor D: Gripper
