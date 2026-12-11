#pragma once

#include <cstddef>
#include <expected>
#include <filesystem>
#include <iosfwd>
#include <map>
#include <span>
#include <string_view>
#include <vector>

#include <common/Error.hpp>
#include <graph/Vertex.hpp>

namespace baigraphs::graph {

using AdjacencyList = std::map<Vertex, std::vector<Vertex>>;

class DirectedGraph {
public:
    [[nodiscard]] static std::expected<DirectedGraph, error::Error>
    FromFile(const std::filesystem::path& path, std::string_view separators = " \t\r\v\f");

    [[nodiscard]] std::expected<void, error::Error>
    AddVertex(Vertex vertex);

    // Precondition: both vertexes is inserted
    [[nodiscard]] std::expected<void, error::Error>
    AddEdge(Vertex source, Vertex successor);

    [[nodiscard]] std::expected<void, error::Error>
    AddStartAndEnd();

    [[nodiscard]] std::expected<DirectedGraph, error::Error>
    BuildReverseGraph() const;

    [[nodiscard]] std::expected<bool, error::Error>
    IsAcyclic() const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    TopologicalSort() const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    Postorder() const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    RPO() const;

    // Precondition: AddStartAndEnd()
    [[nodiscard]] std::expected<DirectedGraph, error::Error>
    BuildDominatorTree() const;

    // Precondition: AddStartAndEnd()
    [[nodiscard]] std::expected<DirectedGraph, error::Error>
    BuildPostDominatorTree() const;

    [[nodiscard]] std::expected<void, error::Error>
    Serialize(std::ostream& output, std::span<const Vertex> order = {}) const;

private:
    struct Component;
    struct DfsFrame;
    class IDfsVisitor;

    [[nodiscard]] std::expected<bool, error::Error>
    DFS(const Vertex& root, IDfsVisitor& visitor, std::vector<DfsFrame>& stack) const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    PostorderFrom(const Vertex& root) const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    RPOFrom(const Vertex& root) const;

    [[nodiscard]] std::expected<AdjacencyList, error::Error>
    BuildPredecessors() const;

    [[nodiscard]] std::expected<DirectedGraph, error::Error>
    BuildDominatorsFrom(const Vertex& root) const;

    [[nodiscard]] std::expected<std::vector<Component>, error::Error>
    BuildSCC() const;

    [[nodiscard]] std::expected<std::vector<Vertex>, error::Error>
    BuildTopologicalOrder() const;

private:

    using InDegrees = std::map<Vertex, std::size_t>;

    [[nodiscard]] std::expected<InDegrees, error::Error>
    CountInDegrees() const;

    AdjacencyList successors_;
};

} // namespace baigraphs::graph
