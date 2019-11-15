using System;
using System.Collections.Generic;
using System.Diagnostics;

namespace _24
{
    [DebuggerDisplay("{first.Value}/{second.Value}")]
    internal class Node
    {
        private readonly Connector first;
        private readonly Connector second;
        private readonly int nodeId;

        public Node(Connector first, Connector second, int nodeId)
        {
            this.first = first;
            this.second = second;
            this.nodeId = nodeId;
        }

        public bool HasFreeConnector => !first.IsTaken || !second.IsTaken;
        public bool IsStartingNode => first.Value == 0 || second.Value == 0;

        public int Value => first.Value + second.Value;

        public bool IsNeighbour(Node other)
        {
            if (!HasFreeConnector || !other.HasFreeConnector || other.Equals(this))
            {
                return false;
            }

            var freeConnector = first.IsTaken ? second : first;

            return (!other.first.IsTaken && freeConnector.Value == other.first.Value) ||
                (!other.second.IsTaken && freeConnector.Value == other.second.Value);
        }

        public Node Clone()
        {
            return new Node(first.Clone(), second.Clone(), nodeId);
        }

        public void Connect(Node other)
        {
            if (!other.IsNeighbour(this))
            {
                throw new InvalidOperationException("Two connecting nodes are not neighbours");
            }
            var otherFreeConnector = other.first.IsTaken ? other.second : other.first;
            var matchingConnector = first.Value == otherFreeConnector.Value ? first : second;

            matchingConnector.Take();
        }

        public override string ToString()
        {
            return $"{first.Value}/{second.Value}";
        }

        public override bool Equals(object obj)
        {
            return obj is Node node &&
                   EqualityComparer<int>.Default.Equals(first.Value, node.first.Value) &&
                   EqualityComparer<int>.Default.Equals(second.Value, node.second.Value) &&
                   EqualityComparer<int>.Default.Equals(nodeId, node.nodeId);
        }

        public override int GetHashCode()
        {
            return HashCode.Combine(first.Value, second.Value, nodeId);
        }
    }
}
