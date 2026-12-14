#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <stdexcept>

constexpr int GRAPH_SIZE = 100;
constexpr std::size_t OVERLAP_SIZE = 2;

struct Fragment
{
    std::string value;
    int prefix;
    int suffix;
    bool used = false;
};

using Graph = std::array<std::vector<std::size_t>, GRAPH_SIZE>;

bool isValidFragment(const std::string& value)
{
    if (value.size() < OVERLAP_SIZE) 
    {
        return false;
    }

    for (char digit : value)
    {
        if (digit < '0' || digit > '9')
        {
            return false;
        }
    }

    return true;
}

std::vector<Fragment> readFragments(const std::string& fileName)
{
    std::ifstream file(fileName);

    if (!file.is_open()) 
    {
        throw std::runtime_error("Unable to open input file.");
    }

    std::vector<Fragment> fragments;
    std::string value;

    while (file >> value) 
    {
        // Remove UTF-8 BOM if present.
        if (value.compare(0, 3, "\xEF\xBB\xBF") == 0)
        {
            value.erase(0, 3);
        }

        if (!isValidFragment(value))
        {
            std::cerr << "Invalid fragment skipped: " << value << '\n';

            continue;
        }

        Fragment fragment;
        fragment.value = value;

        fragment.prefix = std::stoi(value.substr(0, OVERLAP_SIZE));

        fragment.suffix = std::stoi(value.substr(value.size() - OVERLAP_SIZE));

        fragments.push_back(fragment);
    }

    if (file.bad()) {
        std::runtime_error("Error reading input file.");
    }

    return fragments;
}

Graph buildGraph(const std::vector<Fragment>& fragments)
{
    Graph graph{};

    for (std::size_t i = 0; i < fragments.size(); ++i)
    {
        int prefix = fragments[i].prefix;

        graph[prefix].push_back(i);
    }

    for (auto& edges : graph)
    {
        std::stable_sort(
            edges.begin(),
            edges.end(),
            [&fragments](std::size_t a, std::size_t b)
            {
                return fragments[a].value.size() > fragments[b].value.size();
            }
        );
    }

    return graph;
}

std::size_t calculatePotentialLength(int vertex, const Graph& graph,
    const std::vector<Fragment>& fragments, std::array<bool, GRAPH_SIZE>& visited)
{
    if (visited[vertex])
    {
        return 0;
    }

    visited[vertex] = true;

    std::size_t potentialLength = 0;

    for (std::size_t index : graph[vertex])
    {
        const Fragment& fragment = fragments[index];

        if (fragment.used)
        {
            continue;
        }

        potentialLength += fragment.value.size() - OVERLAP_SIZE;

        potentialLength += calculatePotentialLength(fragment.suffix, graph, fragments, visited);
    }

    return potentialLength;
}

void dfs(int vertex, const Graph& graph, std::vector<Fragment>& fragments, std::string& currentSequence,
    std::string& bestSequence, std::size_t maximumLength)
{
    // Update the longest sequence found so far.
    if (currentSequence.size() > bestSequence.size())
    {
        bestSequence = currentSequence;
    }

    // Stop if all possible digits are used.
    if (bestSequence.size() == maximumLength)
    {
        return;
    }

    std::array<bool, GRAPH_SIZE> visited{};

    std::size_t potentialLength = calculatePotentialLength(
        vertex,
        graph,
        fragments,
        visited
    );

    // Skip branches that cannot improve the result.
    if (currentSequence.size() + potentialLength
        <= bestSequence.size())
    {
        return;
    }

    std::array<bool, GRAPH_SIZE> triedSuffixes{};

    for (std::size_t index : graph[vertex])
    {
        Fragment& fragment = fragments[index];

        if (fragment.used)
        {
            continue;
        }

        // Skip equivalent or shorter parallel edges.
        if (triedSuffixes[fragment.suffix])
        {
            continue;
        }
        
        triedSuffixes[fragment.suffix] = true;

        std::size_t previousLength = currentSequence.size();

        fragment.used = true;

        currentSequence.append(
            fragment.value,
            OVERLAP_SIZE
        );

        dfs(
            fragment.suffix,
            graph,
            fragments,
            currentSequence,
            bestSequence,
            maximumLength
        );

        currentSequence.resize(previousLength);

        fragment.used = false;

        if (bestSequence.size() == maximumLength)
        {
            return;
        }
    }
}

std::string findLongestSequence(
    const Graph& graph,
    std::vector<Fragment>& fragments)
{
    std::string bestSequence;

    std::size_t maximumLength = OVERLAP_SIZE;

    // Calculate the theoretical maximum sequence length.
    for (const Fragment& fragment : fragments)
    {
        maximumLength += fragment.value.size() - OVERLAP_SIZE;
    }

    std::string currentSequence;

    currentSequence.reserve(maximumLength);
    bestSequence.reserve(maximumLength);

    // Try every fragment as a starting point.
    for (Fragment& fragment : fragments)
    {
        fragment.used = true;

        currentSequence = fragment.value;

        dfs(
            fragment.suffix,
            graph,
            fragments,
            currentSequence,
            bestSequence,
            maximumLength
        );

        fragment.used = false;

        if (bestSequence.size() == maximumLength) {
            break;
        }
    }

    return bestSequence;
}

void saveResult(
    const std::string& fileName,
    const std::string& sequence) 
{
    std::ofstream file(fileName);

    if (!file.is_open())
    {
        throw std::runtime_error("Unable to open output file.");
    }

    file << sequence << '\n';

    file.close();

    if (!file)
    {
        throw std::runtime_error("Failed to write the result.");
    }
}

int main(int argc, char* argv[])
{
    try
    {
        const std::string inputFile =
            argc > 1 ? argv[1] : "source.txt";

        const std::string outputFile =
            argc > 2 ? argv[2] : "result.txt";

        std::vector<Fragment> fragments = readFragments(inputFile);

        if (fragments.empty())
        {
            std::cerr << "No valid fragments found.\n";

            return 1;
        }

        std::cout << "Loaded fragments: "
            << fragments.size() << '\n';

        const Graph graph = buildGraph(fragments);

        std::cout << "Searching for the longest sequence...\n";

        const std::string result =
            findLongestSequence(graph, fragments);

        saveResult(outputFile, result);

        std::cout << "Longest sequence:\n";
        std::cout << result << "\n\n";

        std::cout << "Sequence length: "
            << result.size() << '\n';

        std::cout << "Result saved to: "
            << outputFile << '\n';

        return 0;
    }
    catch (const std::exception& exception)
    {
        std::cerr << "Error: "
            << exception.what() << '\n';

        return 1;
    }
}

