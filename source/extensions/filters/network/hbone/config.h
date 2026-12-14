// Copyright 2026 Istio Authors. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#pragma once

#include "envoy/server/transport_socket_config.h"

#include "source/common/network/transport_socket_options_impl.h"
#include "source/extensions/transport_sockets/internal_upstream/config.h"

#include "source/extensions/filters/network/hbone/istio_hbone.pb.validate.h"

namespace Envoy {
namespace Extensions {
namespace Istio {
namespace Hbone {

using SocketConfig = envoy::extensions::filters::network::istio_hbone::v3alpha::UpstreamConfig;

class UpstreamSocketFactory : public TransportSockets::PassthroughFactory {
public:
  UpstreamSocketFactory(const SocketConfig& config, Stats::Scope& scope,
                        Network::UpstreamTransportSocketFactoryPtr inner_factory);
  Network::TransportSocketPtr
  createTransportSocket(Network::TransportSocketOptionsConstSharedPtr options,
                        Upstream::HostDescriptionConstSharedPtr host) const override;

private:
  const TransportSockets::InternalUpstream::Config metadata_config_;
};

class SocketConfigFactory : public Server::Configuration::UpstreamTransportSocketConfigFactory {
public:
  std::string name() const override { return "envoy.transport_sockets.istio_hbone"; }
  ProtobufTypes::MessagePtr createEmptyConfigProto() override {
    return std::make_unique<SocketConfig>();
  }
  absl::StatusOr<Network::UpstreamTransportSocketFactoryPtr> createTransportSocketFactory(
      const Protobuf::Message& config,
      Server::Configuration::TransportSocketFactoryContext& context) override;
};

} // namespace Hbone
} // namespace Istio
} // namespace Extensions
} // namespace Envoy
