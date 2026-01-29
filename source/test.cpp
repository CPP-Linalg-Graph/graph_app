#include <gtest/gtest.h>
#include <graph/graph.hpp>
using namespace graph;

TEST(GraphBasic, InsertNode) {
    Graph<int, int, double> g;

    auto [it1, inserted1] = g.insert_node(1, 10);
    EXPECT_TRUE(inserted1);
    EXPECT_NE(it1, g.end());
    EXPECT_EQ(g.size(), 1);
    EXPECT_EQ(it1->first, 1);
    EXPECT_EQ(it1->second.value(), 10);

    auto [it2, inserted2] = g.insert_node(1, 20);
    EXPECT_FALSE(inserted2);
    EXPECT_EQ(it2, it1);
    EXPECT_EQ(it2->second.value(), 10);
    EXPECT_EQ(g.size(), 1);
}

TEST(GraphBasic, InsertOrAssignNode) {
    Graph<int, int, double> g;

    auto [it1, inserted1] = g.insert_or_assign_node(5, 100);
    EXPECT_TRUE(inserted1);
    EXPECT_NE(it1, g.end());
    EXPECT_EQ(g.size(), 1);
    EXPECT_EQ(it1->first, 5);
    EXPECT_EQ(it1->second.value(), 100);

    auto [it2, inserted2] = g.insert_or_assign_node(5, 200);
    EXPECT_FALSE(inserted2);
    EXPECT_EQ(it2, it1);
    EXPECT_EQ(g.size(), 1);
    EXPECT_EQ(it2->second.value(), 200);
}

TEST(GraphBasic, OperatorIndexAndAt) {
    Graph<int, int, double> g;

    g[10] = 42;
    EXPECT_EQ(g.size(), 1);

    auto it = g.find(10);
    ASSERT_NE(it, g.end());
    EXPECT_EQ(it->second.value(), 42);

    EXPECT_EQ(g.at(10), 42);

    g.at(10) = 99;
    EXPECT_EQ(g.at(10), 99);
    EXPECT_EQ(it->second.value(), 99);

    EXPECT_THROW(g.at(999), std::runtime_error);

    const Graph<int, int, double>& cg = g;
    EXPECT_EQ(cg.at(10), 99);
    EXPECT_THROW(cg.at(999), std::runtime_error);
}

TEST(GraphBasic, InsertEdgeRequiresExistingNodes) {
    Graph<int, int, double> g;

    g.insert_node(0, 0);

    EXPECT_THROW(g.insert_edge({0, 1}, 5.0), std::runtime_error);

    g.insert_node(1, 10);

    auto [edge_it, inserted] = g.insert_edge({0, 1}, 2.5);
    EXPECT_TRUE(inserted);

    ASSERT_NE(g.find(0), g.end());
    ASSERT_EQ(g.degree_in(1), 1);
    ASSERT_EQ(g.degree_out(1), 0);

    for (const auto& [to, weight] : g.find(0)->second) {
        EXPECT_EQ(to, 1);
        EXPECT_EQ(weight, 2.5);
    }
}

TEST(GraphBasic, InsertOrAssignEdge) {
    Graph<int, int, double> g;
    g.insert_node(0, 0);
    g.insert_node(1, 10);

    auto [edge_it1, inserted1] = g.insert_or_assign_edge({0, 1}, 1.0);
    EXPECT_TRUE(inserted1);
    ASSERT_NE(g.find(0), g.end());
    ASSERT_EQ(g.degree_in(1), 1);
    ASSERT_EQ(g.degree_out(1), 0);

    for (const auto& [to, weight] : g.find(0)->second) {
        EXPECT_EQ(to, 1);
        EXPECT_EQ(weight, 1.0);
    }

    auto [edge_it2, inserted2] = g.insert_or_assign_edge({0, 1}, 3.5);
    EXPECT_FALSE(inserted2);

    EXPECT_EQ(edge_it1->first, 1);
    EXPECT_EQ(edge_it2->first, 1);

    ASSERT_NE(g.find(0), g.end());
    ASSERT_EQ(g.degree_in(1), 1);
    ASSERT_EQ(g.degree_out(1), 0);

    for (const auto& [to, weight] : g.find(0)->second) {
        EXPECT_EQ(to, 1);
        EXPECT_EQ(weight, 3.5);
    }
}

TEST(GraphBasic, DegreesAndLoop) {
    Graph<int, int, double> g;

    g.insert_node(0, 100);
    g.insert_node(1, 200);
    g.insert_node(2, 300);

    g.insert_edge({0, 1}, 1.0);
    g.insert_edge({0, 2}, 2.0);
    g.insert_edge({2, 2}, 3.0);

    EXPECT_EQ(g.degree_out(0), 2);
    EXPECT_EQ(g.degree_out(1), 0);
    EXPECT_EQ(g.degree_out(2), 1);

    EXPECT_EQ(g.degree_in(0), 0);
    EXPECT_EQ(g.degree_in(1), 1);
    EXPECT_EQ(g.degree_in(2), 2);

    EXPECT_FALSE(g.loop(0));
    EXPECT_FALSE(g.loop(1));
    EXPECT_TRUE(g.loop(2));

    EXPECT_THROW(g.degree_in(666), std::runtime_error);
    EXPECT_THROW(g.degree_out(666), std::runtime_error);
    EXPECT_THROW(g.loop(666), std::runtime_error);
}

TEST(GraphBasic, GraphIteration) {
    Graph<int, int, double> g;
    g.insert_node(1, 10);
    g.insert_node(2, 20);
    g.insert_edge({1, 2}, 5.0);

    const Graph<int, int, double>& cg = g;

    auto it = cg.find(1);
    EXPECT_NE(it, cg.end());
    EXPECT_EQ(it->first, 1);
    EXPECT_EQ(it->second.value(), 10);

    int sum_keys = 0;
    int sum_values = 0;
    for (const auto& [k, node] : cg) {
        sum_keys += k;
        sum_values += node.value();
    }

    EXPECT_EQ(sum_keys, 3);
    EXPECT_EQ(sum_values, 30);

    const auto& node1 = it->second;
    bool has_edge_1_2 = false;
    for (auto e_it = node1.begin(); e_it != node1.end(); ++e_it) {
        if (e_it->first == 2 && e_it->second == 5.0) {
            has_edge_1_2 = true;
            break;
        }
    }
    EXPECT_TRUE(has_edge_1_2);
}