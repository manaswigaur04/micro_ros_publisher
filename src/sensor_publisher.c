#include <stdio.h>
#include <unistd.h>
#include <rcl/rcl.h>
#include <std_msgs/msg/int32.h>

int main(int argc, const char * const * argv)
{
  rcl_init_options_t init_options = rcl_get_zero_initialized_init_options();
  rcl_init_options_init(&init_options, rcl_get_default_allocator());
  
  rcl_context_t context = rcl_get_zero_initialized_context();
  rcl_init(argc, argv, &init_options, &context);

  rcl_node_t node = rcl_get_zero_initialized_node();
  rcl_node_options_t node_options = rcl_node_get_default_options();
  rcl_node_init(&node, "sensor_publisher_node", "", &context, &node_options);

  rcl_publisher_t publisher = rcl_get_zero_initialized_publisher();
  const rosidl_message_type_support_t * ts = ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32);
  rcl_publisher_options_t pub_options = rcl_publisher_get_default_options();
  rcl_publisher_init(&publisher, &node, ts, "/mock_sensor_data", &pub_options);

  std_msgs__msg__Int32 msg;
  std_msgs__msg__Int32__init(&msg);
  msg.data = 0;

  while (rcl_context_is_valid(&context)) {
    msg.data++;
    printf("Publishing: %d\n", msg.data);
    rcl_publish(&publisher, &msg, NULL);
    usleep(500000); 
  }

  rcl_publisher_fini(&publisher, &node);
  rcl_node_fini(&node);
  rcl_init_options_fini(&init_options);
  rcl_shutdown(&context);
  rcl_context_fini(&context);

  return 0;
}
