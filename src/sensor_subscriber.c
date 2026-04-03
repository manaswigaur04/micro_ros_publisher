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
  rcl_node_init(&node, "sensor_subscriber_node", "", &context, &node_options);
  rcl_subscription_t subscriber = rcl_get_zero_initialized_subscription();
  const rosidl_message_type_support_t * ts = ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32);
  rcl_subscription_options_t sub_options = rcl_subscription_get_default_options();
  rcl_subscription_init(&subscriber, &node, ts, "/mock_sensor_data", &sub_options);

  std_msgs__msg__Int32 msg;
  std_msgs__msg__Int32__init(&msg);

  while (rcl_context_is_valid(&context)) {
    rmw_message_info_t message_info;
    rcl_ret_t rc = rcl_take(&subscriber, &msg, &message_info, NULL);
    if (rc == RCL_RET_OK) {
      printf("Received Data: %d\n", msg.data);
    }
    usleep(10000);
  }

  rcl_subscription_fini(&subscriber, &node);
  rcl_node_fini(&node);
  rcl_init_options_fini(&init_options);
  rcl_shutdown(&context);
  rcl_context_fini(&context);

  return 0;
}
