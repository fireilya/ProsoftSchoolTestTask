#include <iostream>
#include <algorithm>
#include <numeric>
#include <memory>
#include <list>
#include <queue>
#include <stack>


class Graph
{
public:
	class Node;
	using NodePtr = std::shared_ptr<Node>;
	using cNodePtr = std::shared_ptr<const Node>;

	class Node : public std::enable_shared_from_this<Node>
	{
	public:

		explicit Node(int value) : m_value(value) {}

		void addChild(const NodePtr& child);
		int maxDepth() const;
		bool operator==(const Node& other) const noexcept { return m_value == other.m_value; }

		const std::list<NodePtr>& childs() const noexcept { return m_childs; }
		int value() const noexcept { return m_value; }

	private:
		int m_value;
		std::list<NodePtr> m_childs;
	};

	NodePtr findNode(int value);
	int maxDepth() const;
	Graph::NodePtr addNode(int value);
private:
	std::list<NodePtr> m_nodes;
};


void Graph::Node::addChild(const NodePtr& child)
{
	if (std::find(m_childs.cbegin(), m_childs.cend(), child) == m_childs.cend()) m_childs.emplace_back(child);
}

int Graph::Node::maxDepth() const
{
	struct GraphNode { cNodePtr graph; uint32_t depth; };
	uint32_t maxDepth = 0;
	std::stack<GraphNode> graphStack;

	graphStack.push({ shared_from_this(), 1});

	while (!graphStack.empty())
	{
		GraphNode currentNode = graphStack.top();
		graphStack.pop();
		maxDepth = std::max(currentNode.depth, maxDepth);
		for (const auto& child : currentNode.graph->childs()) graphStack.push({ child, currentNode.depth + 1 });
	}
	return maxDepth;
}

Graph::NodePtr Graph::findNode(int value)
{
	const auto it = std::find_if(m_nodes.cbegin(), m_nodes.cend(), [value](const NodePtr& node) {return node->value() == value; });
	return it == m_nodes.cend() ? NodePtr() : *it;
}

int Graph::maxDepth() const
{
	int maxDepth = 0;
	for (const auto& node : m_nodes) maxDepth = std::max(maxDepth, node->maxDepth());
	return maxDepth;
}

Graph::NodePtr Graph::addNode(int value)
{
	NodePtr node = findNode(value);
	if (node) return node;
	node = std::make_shared<Node>(value);
	m_nodes.emplace_back(node);
	return node;
}

int main()
{
	int nodesCount, parent, child;
	std::cin >> nodesCount;
	Graph graph;
	for (size_t i = 0; i < nodesCount; i++)
	{
		std::cin >> parent >> child;
		Graph::NodePtr parentNode = graph.addNode(parent);
		Graph::NodePtr childNode = graph.addNode(child);
		parentNode->addChild(childNode);
	}
	std::cout << graph.maxDepth() << std::endl;
}
