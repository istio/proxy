# Copyright 2026 Istio Authors. All Rights Reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

load(
    "@envoy//bazel:envoy_build_system.bzl",
    "envoy_cc_library",
    "envoy_cc_test",
    "envoy_proto_library",
)

package(default_visibility = ["//visibility:public"])

licenses(["notice"])

envoy_proto_library(
    name = "config",
    srcs = ["istio_hbone.proto"],
    deps = [
        "@envoy_api//envoy/config/core/v3:pkg",
        "@envoy_api//envoy/extensions/transport_sockets/internal_upstream/v3:pkg",
        "@xds//udpa/annotations:pkg",
        "@xds//xds/annotations/v3:pkg",
    ],
)

envoy_cc_library(
    name = "hbone_lib",
    srcs = ["hbone.cc"],
    hdrs = ["hbone.h"],
    repository = "@envoy",
    deps = [
        "@abseil-cpp//absl/strings",
        "@envoy//envoy/event:dispatcher_interface",
        "@envoy//envoy/event:file_event_interface",
        "@envoy//envoy/stream_info:filter_state_interface",
        "@envoy//source/common/network:raw_buffer_socket_lib",
        "@envoy//source/extensions/io_socket/user_space:io_handle_lib",
        "@envoy//source/extensions/transport_sockets/internal_upstream",
    ],
)

envoy_cc_library(
    name = "pool_config",
    srcs = ["pool.cc"],
    hdrs = ["pool.h"],
    repository = "@envoy",
    deps = [
        ":config_cc_proto",
        ":hbone_lib",
        "@envoy//envoy/router:router_filter_interface",
        "@envoy//envoy/router:router_interface",
        "@envoy//envoy/stream_info:bool_accessor_interface",
        "@envoy//envoy/tcp:upstream_interface",
        "@envoy//source/common/common:assert_lib",
        "@envoy//source/common/config:utility_lib",
        "@envoy//source/common/tcp_proxy:upstream_lib",
        "@envoy//source/extensions/upstreams/http/generic:config",
        "@envoy//source/extensions/upstreams/tcp/generic:config",
    ],
    alwayslink = 1,
)

# Linking the socket also registers both HTTP and TCP connection pool factories.
envoy_cc_library(
    name = "upstream_config",
    srcs = ["config.cc"],
    hdrs = ["config.h"],
    repository = "@envoy",
    deps = [
        ":config_cc_proto",
        ":hbone_lib",
        ":pool_config",
        "@envoy//envoy/registry",
        "@envoy//envoy/server:transport_socket_config_interface",
        "@envoy//source/common/config:utility_lib",
        "@envoy//source/common/network:raw_buffer_socket_lib",
        "@envoy//source/common/network:transport_socket_options_lib",
        "@envoy//source/extensions/transport_sockets/internal_upstream:config",
    ],
    alwayslink = 1,
)

envoy_cc_test(
    name = "hbone_test",
    srcs = ["hbone_test.cc"],
    repository = "@envoy",
    deps = [
        ":hbone_lib",
        "@envoy//source/common/buffer:buffer_lib",
        "@envoy//source/common/network:address_lib",
        "@envoy//source/common/network:connection_lib",
        "@envoy//source/common/network:listen_socket_lib",
        "@envoy//source/common/stream_info:filter_state_lib",
        "@envoy//source/extensions/io_socket/user_space:io_handle_impl_lib",
        "@envoy//test/mocks/network:io_handle_mocks",
        "@envoy//test/mocks/network:network_mocks",
        "@envoy//test/test_common:simulated_time_system_lib",
        "@envoy//test/test_common:utility_lib",
    ],
)

envoy_cc_test(
    name = "pool_test",
    srcs = ["pool_test.cc"],
    repository = "@envoy",
    deps = [
        ":hbone_lib",
        ":pool_config",
        "@envoy//source/common/stream_info:bool_accessor_lib",
        "@envoy//source/common/stream_info:stream_info_lib",
        "@envoy//source/common/tcp_proxy",
        "@envoy//test/mocks/http:http_mocks",
        "@envoy//test/mocks/network:network_mocks",
        "@envoy//test/mocks/router:router_filter_interface",
        "@envoy//test/mocks/router:router_mocks",
        "@envoy//test/mocks/server:factory_context_mocks",
        "@envoy//test/mocks/tcp:tcp_mocks",
        "@envoy//test/mocks/upstream:upstream_mocks",
        "@envoy//test/test_common:registry_lib",
        "@envoy//test/test_common:simulated_time_system_lib",
        "@envoy//test/test_common:utility_lib",
        "@envoy_api//envoy/extensions/upstreams/http/generic/v3:pkg_cc_proto",
        "@envoy_api//envoy/extensions/upstreams/tcp/generic/v3:pkg_cc_proto",
    ],
)

envoy_cc_test(
    name = "hbone_integration_test",
    size = "large",
    srcs = ["hbone_integration_test.cc"],
    repository = "@envoy",
    deps = [
        ":pool_config",
        ":upstream_config",
        "@envoy//contrib/istio/filters/network/peer_metadata/source:config",
        "@envoy//source/extensions/bootstrap/internal_listener:config",
        "@envoy//source/extensions/filters/network/tcp_proxy:config",
        "@envoy//source/extensions/retry/host/previous_hosts:config",
        "@envoy//test/integration:http_integration_lib",
        "@envoy//test/test_common:network_utility_lib",
        "@envoy//test/test_common:utility_lib",
        "@envoy_api//envoy/config/bootstrap/v3:pkg_cc_proto",
        "@envoy_api//envoy/extensions/bootstrap/internal_listener/v3:pkg_cc_proto",
        "@envoy_api//envoy/extensions/filters/network/http_connection_manager/v3:pkg_cc_proto",
        "@envoy_api//envoy/extensions/retry/host/previous_hosts/v3:pkg_cc_proto",
        "@envoy_api//envoy/extensions/transport_sockets/tls/v3:pkg_cc_proto",
    ],
)
