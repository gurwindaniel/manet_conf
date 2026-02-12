#ifndef MANET_AI_ROUTING_PROTOCOL_H
#define MANET_AI_ROUTING_PROTOCOL_H

#include "ns3/aodv-routing-protocol.h"
#include "ns3/ipv4-routing-protocol.h"
#include "ns3/nstime.h"

namespace ns3
{

/**
 * Lightweight ns-3 port of the Python MANET routing idea.
 *
 * This protocol keeps the integration points for reliability/delay/throughput
 * scoring, but delegates route discovery/maintenance to AODV so that ns-3
 * V4PingHelper works immediately in multi-hop ad-hoc scenarios.
 */
class ManetAiRoutingProtocol : public Ipv4RoutingProtocol
{
public:
  static TypeId GetTypeId();

  ManetAiRoutingProtocol();
  ~ManetAiRoutingProtocol() override;

  // Tuning knobs analogous to alpha/beta/gamma/delta from the Python version.
  void SetFusionWeights(double alpha, double beta, double gamma, double delta);

  // Ipv4RoutingProtocol API.
  Ptr<Ipv4Route> RouteOutput(Ptr<Packet> p,
                             const Ipv4Header& header,
                             Ptr<NetDevice> oif,
                             Socket::SocketErrno& sockerr) override;

  bool RouteInput(Ptr<const Packet> p,
                  const Ipv4Header& header,
                  Ptr<const NetDevice> idev,
                  const UnicastForwardCallback& ucb,
                  const MulticastForwardCallback& mcb,
                  const LocalDeliverCallback& lcb,
                  const ErrorCallback& ecb) override;

  void NotifyInterfaceUp(uint32_t interface) override;
  void NotifyInterfaceDown(uint32_t interface) override;
  void NotifyAddAddress(uint32_t interface, Ipv4InterfaceAddress address) override;
  void NotifyRemoveAddress(uint32_t interface, Ipv4InterfaceAddress address) override;
  void SetIpv4(Ptr<Ipv4> ipv4) override;
  void PrintRoutingTable(Ptr<OutputStreamWrapper> stream, Time::Unit unit = Time::S) const override;

private:
  Ptr<aodv::RoutingProtocol> m_delegate;
  Ptr<Ipv4> m_ipv4;

  // Same concept as Python fusion weights.
  double m_alpha;
  double m_beta;
  double m_gamma;
  double m_delta;
};

} // namespace ns3

#endif // MANET_AI_ROUTING_PROTOCOL_H
