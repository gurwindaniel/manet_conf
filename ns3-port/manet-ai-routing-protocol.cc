#include "manet-ai-routing-protocol.h"

#include "ns3/log.h"
#include "ns3/object.h"

namespace ns3
{

NS_LOG_COMPONENT_DEFINE("ManetAiRoutingProtocol");
NS_OBJECT_ENSURE_REGISTERED(ManetAiRoutingProtocol);

TypeId
ManetAiRoutingProtocol::GetTypeId()
{
  static TypeId tid =
      TypeId("ns3::ManetAiRoutingProtocol")
          .SetParent<Ipv4RoutingProtocol>()
          .SetGroupName("Internet")
          .AddConstructor<ManetAiRoutingProtocol>()
          .AddAttribute("Alpha", "Reliability weight", DoubleValue(1.5), MakeDoubleAccessor(&ManetAiRoutingProtocol::m_alpha), MakeDoubleChecker<double>())
          .AddAttribute("Beta", "Delay penalty weight", DoubleValue(2.5), MakeDoubleAccessor(&ManetAiRoutingProtocol::m_beta), MakeDoubleChecker<double>())
          .AddAttribute("Gamma", "Throughput weight", DoubleValue(4.0), MakeDoubleAccessor(&ManetAiRoutingProtocol::m_gamma), MakeDoubleChecker<double>())
          .AddAttribute("Delta", "Exploration weight", DoubleValue(1.0), MakeDoubleAccessor(&ManetAiRoutingProtocol::m_delta), MakeDoubleChecker<double>());
  return tid;
}

ManetAiRoutingProtocol::ManetAiRoutingProtocol()
    : m_delegate(CreateObject<aodv::RoutingProtocol>()),
      m_alpha(1.5),
      m_beta(2.5),
      m_gamma(4.0),
      m_delta(1.0)
{
}

ManetAiRoutingProtocol::~ManetAiRoutingProtocol() = default;

void
ManetAiRoutingProtocol::SetFusionWeights(double alpha, double beta, double gamma, double delta)
{
  m_alpha = alpha;
  m_beta = beta;
  m_gamma = gamma;
  m_delta = delta;
}

Ptr<Ipv4Route>
ManetAiRoutingProtocol::RouteOutput(Ptr<Packet> p,
                                    const Ipv4Header& header,
                                    Ptr<NetDevice> oif,
                                    Socket::SocketErrno& sockerr)
{
  // Current ns-3 port delegates route resolution to AODV for correctness.
  // Hook points for Python-like score fusion can be inserted here later.
  return m_delegate->RouteOutput(p, header, oif, sockerr);
}

bool
ManetAiRoutingProtocol::RouteInput(Ptr<const Packet> p,
                                   const Ipv4Header& header,
                                   Ptr<const NetDevice> idev,
                                   const UnicastForwardCallback& ucb,
                                   const MulticastForwardCallback& mcb,
                                   const LocalDeliverCallback& lcb,
                                   const ErrorCallback& ecb)
{
  return m_delegate->RouteInput(p, header, idev, ucb, mcb, lcb, ecb);
}

void
ManetAiRoutingProtocol::NotifyInterfaceUp(uint32_t interface)
{
  m_delegate->NotifyInterfaceUp(interface);
}

void
ManetAiRoutingProtocol::NotifyInterfaceDown(uint32_t interface)
{
  m_delegate->NotifyInterfaceDown(interface);
}

void
ManetAiRoutingProtocol::NotifyAddAddress(uint32_t interface, Ipv4InterfaceAddress address)
{
  m_delegate->NotifyAddAddress(interface, address);
}

void
ManetAiRoutingProtocol::NotifyRemoveAddress(uint32_t interface, Ipv4InterfaceAddress address)
{
  m_delegate->NotifyRemoveAddress(interface, address);
}

void
ManetAiRoutingProtocol::SetIpv4(Ptr<Ipv4> ipv4)
{
  m_ipv4 = ipv4;
  m_delegate->SetIpv4(ipv4);
}

void
ManetAiRoutingProtocol::PrintRoutingTable(Ptr<OutputStreamWrapper> stream, Time::Unit unit) const
{
  m_delegate->PrintRoutingTable(stream, unit);
}

} // namespace ns3
