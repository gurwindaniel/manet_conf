#ifndef MANET_AI_ROUTING_HELPER_H
#define MANET_AI_ROUTING_HELPER_H

#include "manet-ai-routing-protocol.h"

#include "ns3/ipv4-routing-helper.h"
#include "ns3/object-factory.h"

namespace ns3
{

class ManetAiRoutingHelper : public Ipv4RoutingHelper
{
public:
  ManetAiRoutingHelper();
  ~ManetAiRoutingHelper() override;

  ManetAiRoutingHelper* Copy() const override;
  Ptr<Ipv4RoutingProtocol> Create(Ptr<Node> node) const override;

  void Set(std::string name, const AttributeValue& value);

private:
  ObjectFactory m_factory;
};

} // namespace ns3

#endif // MANET_AI_ROUTING_HELPER_H
