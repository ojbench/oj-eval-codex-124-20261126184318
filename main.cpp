#include <algorithm>
#include <cstdio>
#include <vector>

class FastInput {
    static constexpr int size = 1 << 16;
    char buffer[size];
    int position = 0, length = 0;

    int next() {
        if (position == length) {
            length = static_cast<int>(std::fread(buffer, 1, size, stdin));
            position = 0;
            if (length == 0) return EOF;
        }
        return buffer[position++];
    }

public:
    int read() {
        int c = next();
        while (c != EOF && c <= ' ') c = next();
        int value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 + c - '0';
            c = next();
        }
        return value;
    }
};

class OccupancyTree {
    std::vector<int> maximum, lazy;

public:
    explicit OccupancyTree(int segments)
        : maximum(4 * segments + 4), lazy(4 * segments + 4) {}

    // A node's maximum includes its own lazy value, but not its ancestors'.
    int query(int node, int left, int right, int first, int last) const {
        if (first <= left && right <= last) return maximum[node];
        int middle = (left + right) / 2;
        int result = 0;
        if (first <= middle)
            result = query(node * 2, left, middle, first, last);
        if (last > middle)
            result = std::max(result,
                query(node * 2 + 1, middle + 1, right, first, last));
        return result + lazy[node];
    }

    void add(int node, int left, int right, int first, int last, int count) {
        if (first <= left && right <= last) {
            maximum[node] += count;
            lazy[node] += count;
            return;
        }
        int middle = (left + right) / 2;
        if (first <= middle) add(node * 2, left, middle, first, last, count);
        if (last > middle) add(node * 2 + 1, middle + 1, right, first, last, count);
        maximum[node] = lazy[node] + std::max(maximum[node * 2], maximum[node * 2 + 1]);
    }
};

int main() {
    FastInput input;
    int stations = input.read();
    int capacity = input.read();
    int orders = input.read();
    int segments = std::max(1, stations - 1);
    OccupancyTree tree(segments);
    std::vector<char> output;
    output.reserve(2 * orders);
    for (int i = 0; i < orders; ++i) {
        int first = input.read();
        int last = input.read() - 1;
        int count = input.read();
        bool accepted = first > last ||
            tree.query(1, 1, segments, first, last) <= capacity - count;
        if (accepted && first <= last)
            tree.add(1, 1, segments, first, last, count);
        output.push_back(accepted ? 'T' : 'N');
        output.push_back('\n');
    }
    std::fwrite(output.data(), 1, output.size(), stdout);
}
