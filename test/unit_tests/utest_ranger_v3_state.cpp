// Copyright 2026 Hongfei Wan
// SPDX-License-Identifier: Apache-2.0

#include <algorithm>
#include <iterator>

#include "gtest/gtest.h"

#include "ugv_sdk/details/protocol_v2/protocol_v2_parser.hpp"

using namespace westonrobot;

TEST(RangerMiniV3State, PreservesSystemStateTail) {
  can_frame frame{};
  frame.can_id = 0x211;
  frame.can_dlc = 8;
  const uint8_t data[8] = {0x02, 0x01, 0x01, 0xde,
                           0x00, 0x00, 0x00, 0xf9};
  std::copy(std::begin(data), std::end(data), frame.data);

  AgxMessage message{};
  ProtocolV2Parser parser;
  ASSERT_TRUE(parser.DecodeMessage(&frame, &message));
  EXPECT_EQ(message.type, AgxMsgSystemState);
  EXPECT_EQ(message.body.system_state_msg.vehicle_state, 0x02);
  EXPECT_EQ(message.body.system_state_msg.control_mode, 0x01);
  EXPECT_FLOAT_EQ(message.body.system_state_msg.battery_voltage, 47.8F);
  EXPECT_EQ(message.body.system_state_msg.error_code, 0x0000);
  EXPECT_EQ(message.body.system_state_msg.system_state_tail, 0x00f9);
}
