using System;
using System.Collections;
using System.Collections.Generic;
using System.IO;
using System.Linq;

namespace _24
{
    internal class Challenge24 : ChallengeBase<int, int, int>
    {
        public Challenge24()
        {
            var input = File.ReadAllText(@".\input.txt");
            var testInput = @"0/2
                        2/2
                        2/3
                        3/4
                        3/5
                        0/1
                        10/1
                        9/10";

            RegisterFirstTestCase(testInput, 0, 31);
            RegisterFirstRun(input, 0);
            RegisterSecondRun(testInput, 0);
        }

        protected override int SolveFirst(string input, int param)
        {
            var maxVal = 0;
            var nodes = ParseInput(input);
            var graph = new Graph(nodes);
            var dfs = new Dfs(ns =>
            {
                var value = ns.Sum(n => n.Value);
                if (value > maxVal)
                {
                    maxVal = value;
                }
            });

            foreach(var node in nodes.Where(n => n.IsStartingNode))
            {
                dfs.Run(graph, node);
            }

            return maxVal;
        }

        private void Process(IEnumerable<Node> nodes)
        {
            foreach(var node in nodes)
            {
                Console.Write(node + "->");
            }
            Console.WriteLine();
        }

        protected override int SolveSecond(string input, int param)
        {
            throw new NotImplementedException();
        }

        private IEnumerable<Node> ParseInput(string input)
        {
            var nodes = new List<Node>();
            var lines = input.Split(Environment.NewLine).Select(l => l.Trim());

            var i = 0;
            foreach (var line in lines)
            {
                var parts = line.Split('/');
                var first = int.Parse(parts[0]);
                var second = int.Parse(parts[1]);
                nodes.Add(new Node(new Connector(first), new Connector(second), i));
                i++;
            }

            return nodes;
        }
    }
}
