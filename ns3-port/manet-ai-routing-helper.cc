#include "manet-ai-routing-helper.h"

#include "ns3/node.h"

namespace ns3
{

ManetAiRoutingHelper::ManetAiRoutingHelper()
{
  m_factory.SetTypeId("ns3::ManetAiRoutingProtocol");
}

ManetAiRoutingHelper::~ManetAiRoutingHelper() = default;

ManetAiRoutingHelper*
ManetAiRoutingHelper::Copy() const
{
  return new ManetAiRoutingHelper(*this);
}

Ptr<Ipv4RoutingProtocol>
ManetAiRoutingHelper::Create(Ptr<Node> node) const
{
  Ptr<ManetAiRoutingProtocol> agent = m_factory.Create<ManetAiRoutingProtocol>();
  node->AggregateObject(agent);
  return agent;
}

void
ManetAiRoutingHelper::Set(std::string name, const AttributeValue& value)
{
  m_factory.Set(name, value);
}

} // namespace ns3
