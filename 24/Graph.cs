using System;
using System.Collections.Generic;
using System.Linq;

namespace _24
{
    internal class Graph
    {
        private readonly IEnumerable<Node> nodes;

        public Graph(IEnumerable<Node> nodes)
        {
            this.nodes = nodes;
        }

        public IEnumerable<Node> GetNeighbours(Node node)
        {
            return nodes.Where(n => node.IsNeighbour(n));
        }
    }
}
