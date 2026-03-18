#include <chrono>
#include <thread>

#include "Image/ImagePubSubTypes.h"
#include "bitbot_efc/dds/dds_pubsub.hpp"

constexpr int kDomainId{0};
constexpr std::string_view kParticipantName{"TestDepthImagePublisher"};
constexpr std::string_view kTopicName{"rt/camera/depth/image_raw"};

// Default depth camera resolution
constexpr uint32_t kImageWidth{640};
constexpr uint32_t kImageHeight{480};
constexpr std::string_view kEncoding{"16UC1"};

int main() {
  // Create DDS publisher for Image type on domain 0
  auto publisher =
      std::make_shared<bitbot::DdsPublisher<sensor_msgs::msg::ImagePubSubType>>(
          kDomainId, kParticipantName.data(), kTopicName.data());

  std::cout << "Created Image publisher on domain " << kDomainId
            << " with topic: " << kTopicName << std::endl;

  // Create Image message
  auto image_msg = std::make_shared<sensor_msgs::msg::Image>();

  // Set image dimensions
  image_msg->width(kImageWidth);
  image_msg->height(kImageHeight);

  // Set encoding (16UC1 is common for depth data - 16-bit unsigned integer)
  image_msg->encoding(std::string(kEncoding));

  // Set endianness (0 = little endian, 1 = big endian)
  image_msg->is_bigendian(0);

  // Step is the full row length in bytes (width * bytes_per_pixel)
  image_msg->step(kImageWidth * 2);

  // Resize data vector to hold of image (width * height * bytes_per_pixel)
  size_t data_size = kImageWidth * kImageHeight * 2;
  image_msg->data().resize(data_size);
  image_msg->data().assign(data_size, 0);  // Initialize with zeros

  // Set header frame_id
  image_msg->header().frame_id("depth_camera_frame");

  uint32_t frame_count = 0;

  while (true) {
    // Update timestamp
    auto now = std::chrono::system_clock::now();
    auto duration = now.time_since_epoch();
    auto sec =
        std::chrono::duration_cast<std::chrono::seconds>(duration).count();
    auto nanosec = std::chrono::duration_cast<std::chrono::nanoseconds>(
                       duration - std::chrono::seconds(sec))
                       .count();

    image_msg->header().stamp().sec(static_cast<int32_t>(sec));
    image_msg->header().stamp().nanosec(static_cast<uint32_t>(nanosec));

    // Generate fake depth data (pattern that changes with frame count)
    // For a real depth camera, this would be actual depth values
    for (uint32_t y = 0; y < kImageHeight; ++y) {
      for (uint32_t x = 0; x < kImageWidth; ++x) {
        // Generate a gradient pattern that changes with frame_count
        uint16_t depth_value =
            static_cast<uint16_t>((x + y + frame_count) % 10000);

        // Store as 16-bit little-endian
        size_t index = (y * kImageWidth + x) * 2;
        image_msg->data()[index] = depth_value & 0xFF;      // Low byte
        image_msg->data()[index + 1] = (depth_value >> 8);  // High byte
      }
    }

    // Publish the image
    publisher->Publish(image_msg);

    if (frame_count++ % 30 == 0) {
      std::cout << "Published depth image frame " << frame_count
                << " - Size: " << image_msg->width() << "x"
                << image_msg->height()
                << ", Data size: " << image_msg->data().size() << " bytes"
                << std::endl;
    }

    // Publish at ~30 FPS
    std::this_thread::sleep_for(std::chrono::milliseconds(33));
  }

  return 0;
}
