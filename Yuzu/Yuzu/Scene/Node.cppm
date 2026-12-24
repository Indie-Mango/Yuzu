export module Yuzu.Scene:Node;

import std;

export namespace Yuzu {
    class Node
    {
    public:
        virtual ~Node() = default;

        virtual void Update() {}
        virtual void FixedUpdate() {}
        virtual void Render() {}

        Node* GetParent() const { return m_Parent; }
        void SetParent(Node* parent)
        {
            if (m_Parent)
            {
                m_Parent->m_Children.erase(std::ranges::find(m_Children, this));
            }

            m_Parent = parent;
            m_Parent->m_Children.push_back(this);
        }

    protected:
        Node* m_Parent = nullptr;
        std::vector<Node*> m_Children;
    };
} // namespace Yuzu
