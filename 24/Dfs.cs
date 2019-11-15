using System;
using System.Collections.Generic;

namespace _24
{
    internal class Dfs
    {
        private readonly Action<IEnumerable<Node>> resultCallback;
        private Graph graph;

        public Dfs(Action<IEnumerable<Node>> resultCallback)
        {
            this.resultCallback = resultCallback;
        }

        public void Run(Graph graph, Node startingNode)
        {
            this.graph = graph;

            RunRecursive(startingNode, new HashSet<Node>());
        }

        private void RunRecursive(Node currentNode, HashSet<Node> parents)
        {
            if (parents.Contains(currentNode))
            {
                return;
            }

            parents.Add(currentNode);

            resultCallback(parents);

            var neighbours = graph.GetNeighbours(currentNode);
            foreach (var node in neighbours)
            {
                var clone = node.Clone();
                clone.Connect(currentNode);
                RunRecursive(clone, parents);
            }

            parents.Remove(currentNode);
        }
    }
}
