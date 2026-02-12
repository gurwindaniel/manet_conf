# ns-3 Port: MANET custom routing with steady-state mobility

This folder ports your Python prototype (`manet_06.py`) into an ns-3-compatible C++ layout.

## What is included

- `manet-ai-routing-protocol.{h,cc}`: custom routing protocol class (`ManetAiRoutingProtocol`).
- `manet-ai-routing-helper.{h,cc}`: helper to install the protocol in `InternetStackHelper`.
- `examples/manet-ai-ping.cc`: runnable MANET scenario using:
  - ad-hoc Wi-Fi,
  - `SteadyStateRandomWaypointMobilityModel`,
  - ns-3 `V4PingHelper` to verify end-to-end connectivity.

## Why AODV delegation is used

Your Python design has learned/fused next-hop selection logic. In ns-3, a complete multi-hop routing protocol must also implement robust route discovery/maintenance.

To ensure ping works right now, this first port delegates route discovery and forwarding to `ns3::aodv::RoutingProtocol` internally, while preserving explicit fusion-weight knobs (`Alpha/Beta/Gamma/Delta`) and protocol extension points.

This gives a working baseline that is easy to evolve into a fully native MANET-AI scorer.

## How to use in an ns-3 tree

1. Copy these files into your ns-3 source tree, for example:
   - `src/internet/model/manet-ai-routing-protocol.{h,cc}`
   - `src/internet/helper/manet-ai-routing-helper.{h,cc}`
   - `scratch/manet-ai-ping.cc`
2. Add the new files to the relevant `CMakeLists.txt` (or waf build list for older ns-3).
3. Build and run:

```bash
./ns3 run scratch/manet-ai-ping
```

Optional parameters:

```bash
./ns3 run "scratch/manet-ai-ping --nNodes=100 --simTime=200"
```

## Mapping from Python prototype

- **Fusion weights** (`alpha/beta/gamma/delta`) -> ns-3 attributes (`Alpha/Beta/Gamma/Delta`).
- **Mobility** -> `SteadyStateRandomWaypointMobilityModel`.
- **Ping utility check** -> `V4PingHelper` in the provided example.

## Next extension points

To fully replicate your custom scorer in ns-3:

- Implement a per-neighbor score table in `RouteOutput`.
- Feed score inputs from ns-3 traces (link success, queue occupancy, delay estimates, residual energy).
- Use these scores to bias or override candidate next hops before delegating/falling back.
