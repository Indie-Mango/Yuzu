export module Yuzu.Scene:Node2D;
import :Node;

import Yuzu.Core;

export namespace Yuzu {
    class Node2D : public Node
    {
    public:
        Math::Vec2 Position;
        Math::Vec2 Rotation; // In radians
        Math::Vec2 Scale;
    };
} // namespace Yuzu
