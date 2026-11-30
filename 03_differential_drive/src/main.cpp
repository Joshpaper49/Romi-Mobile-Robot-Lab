
#include <Arduino.h>
#include <Romi32U4.h>

Romi32U4Encoders encoders;
Romi32U4Motors motors;

double counts_per_rev{1440.0};
double wheel_diameter{7.0};
double track_width{14.1};

struct movementPair
{
  int desired_distance{};
  int degree{};
  bool is_linear{};
};

movementPair move_array[4]{
    {30, 0, true},
    {0, 90, false},
    {0, -90, false},
    {-30, 0, true}};

bool driveTo(movementPair value, double center_dist, double degree);

void setup()
{
  Serial.begin(9600);

  delay(15000);

  encoders.getCountsAndResetLeft();
  encoders.getCountsAndResetRight();
}

void loop()
{
  static size_t current_index = 0;

  const size_t move_size = sizeof(move_array) / sizeof(move_array[0]);

  if (current_index >= move_size)
  {
    motors.setSpeeds(0, 0);
    return;
  }

  int32_t left_counts = encoders.getCountsLeft();
  int32_t right_counts = encoders.getCountsRight();

  double left_distance = (left_counts / counts_per_rev) * wheel_diameter * PI;
  double right_distance = (right_counts / counts_per_rev) * wheel_diameter * PI;

  double center_distance = (left_distance + right_distance) / 2.0;

  double current_heading = ((right_distance - left_distance) / track_width) * (180.0 / PI);

  bool result = driveTo(move_array[current_index], center_distance, current_heading);

  if (result)
  {
    // Allow the robot to come to a complete stop
    delay(15000);

    // Read final encoder counts, including residual movement
    left_counts = encoders.getCountsLeft();
    right_counts = encoders.getCountsRight();

    // Recalculate final distance and heading
    left_distance = (left_counts / counts_per_rev) * wheel_diameter * PI;
    right_distance = (right_counts / counts_per_rev) * wheel_diameter * PI;

    center_distance = (left_distance + right_distance) / 2.0;

    current_heading = ((right_distance - left_distance) / track_width) * (180.0 / PI);

    // Print results
    Serial.print("Movement: ");
    Serial.println(current_index + 1);

    Serial.print("Desired distance: ");
    Serial.print(move_array[current_index].desired_distance);
    Serial.println(" cm");

    Serial.print("Desired rotation: ");
    Serial.print(move_array[current_index].degree);
    Serial.println(" degrees");

    Serial.print("Left counts: ");
    Serial.println(left_counts);

    Serial.print("Right counts: ");
    Serial.println(right_counts);

    Serial.print("Final center distance: ");
    Serial.print(center_distance);
    Serial.println(" cm");

    Serial.print("Final heading change: ");
    Serial.print(current_heading);
    Serial.println(" degrees");

    Serial.println("------------------------");

    // Reset encoders after residual movement has stopped
    encoders.getCountsAndResetLeft();
    encoders.getCountsAndResetRight();

    current_index++;
  }
}

bool driveTo(movementPair value, double center_dist, double degree)
{
  int motor_speed{100};

  int sign_dist = (value.desired_distance < 0) ? -1 : 1;
  int sign_deg = (value.degree < 0) ? -1 : 1;

  if (value.is_linear)
  {
    bool finished = (sign_dist > 0)
        ? (center_dist >= value.desired_distance)
        : (center_dist <= value.desired_distance);

    if (finished)
    {
      motors.setSpeeds(0, 0);
      return true;
    }

    motor_speed *= sign_dist;
    motors.setSpeeds(motor_speed, motor_speed);
  }
  else
  {
    bool finished = (sign_deg > 0)
        ? (degree >= value.degree)
        : (degree <= value.degree);

    if (finished)
    {
      motors.setSpeeds(0, 0);
      return true;
    }

    sign_deg > 0
        ? motors.setSpeeds(-motor_speed, motor_speed)
        : motors.setSpeeds(motor_speed, -motor_speed);
  }

  return false;
}
