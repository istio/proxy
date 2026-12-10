# HBONE CONNECT wait

This is the proxy-local copy of Envoy's HBONE CONNECT wait adapter for Istio 1.31,
ported from envoyproxy/envoy commit
`8da35f74e542116987f9a6f7ca6b0cf18c895619` (PR #48743).

The transport socket delays internal connection readiness until HTTP/2 CONNECT
acceptance. The paired HTTP and TCP pool factories handle permanent tunnel
rejections before application retry and outlier accounting. CONNECT 401 becomes
application HTTP 403 with the UF response flag; the original tunnel status remains
in the failure diagnostics. Transient failures retain ordinary pool behavior.

The extension names and configuration protobuf package match upstream Envoy:

- `envoy.transport_sockets.istio_hbone` / `UpstreamConfig`
- `envoy.upstreams.istio_hbone` / `ConnectionPoolConfig`
- Protobuf package: `envoy.extensions.filters.network.istio_hbone.v3alpha`

Use the pool extension on both application and HBONE origination clusters,
including both layers of double HBONE. Origination listeners use the stock TCP
proxy filter. CONNECT establishment must be immediate: do not configure POST
tunneling, deferred upstream connection establishment, or per-connection
`envoy.tcp_proxy.disable_tunneling` with the adapter socket. Matching Pilot wiring
is required; compiling the extension does not enable it for existing proxies.

The implementation and tests retain upstream behavior. Changes here are build
labels, include paths, explicit smart-pointer null matchers for the older Google
Mock, and removal of a test override for the newer peer-metadata registry, which
Envoy 1.39 does not have. The small patch in
`patches/envoy-hbone-peer-metadata.patch` lets the pinned Envoy contrib filter
consume the metadata preamble on the adapter's origination listeners. Without it,
double-HBONE responses can fail HTTP parsing. The integration tests cover both
listener names, with and without baggage.

Run the focused checks in the normal proxy build container:

```sh
bazel test --config=release \
  //source/extensions/filters/network/hbone:hbone_test \
  //source/extensions/filters/network/hbone:pool_test \
  //source/extensions/filters/network/hbone:hbone_integration_test \
  @envoy//contrib/istio/filters/network/peer_metadata/test:peer_metadata_test
bazel build --config=release //:envoy
```

`make test` also runs these C++ tests before the existing Go end-to-end suite.
The integration suite exercises both TCP tunneling pool implementations. Run it
with `--test_env=ENVOY_IP_TEST_VERSIONS=v4only` and `v6only` to cover both IP families.
An `--override_repository=envoy=...` bypasses WORKSPACE archive patches; any local
Envoy override must include the peer-metadata allowlist change too.

When moving to an Envoy release with the upstream adapter, remove these local
factories/protos and the archive patch, and enable the upstream extension targets
instead. Never link both implementations into the same binary. No type URL or
user configuration migration should be needed.
