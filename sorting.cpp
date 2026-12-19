#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <ctime>
#include <utility>
#include <algorithm>
#include <random>
#include <string>
#include <stdexcept>

using namespace std;

void generate_random_data(vector<int> &arr, mt19937 &gen)
{
    uniform_int_distribution<int> dist(1, 100);
    for (int &x : arr)
    {
        x = dist(gen);
    }
}

struct Operations
{
    long long comparisons = 0;
    long long swaps = 0;
};

void bubble_sort(vector<int> &arr)
{
    for (int right = int(arr.size()) - 1; right > 0; right--)
    {
        bool changed = false;
        for (int i = 0; i < right; i++)
        {
            if (arr[i] > arr[i + 1])
            {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                changed = true;
            }
        }
        if (!changed) break;
    }
}

void shaker_sort(vector<int> &arr)
{
    int left = 0, right = int(arr.size()) - 1;
    while (left < right)
    {
        bool changed = false;
        for (int i = left; i < right; i++)
        {
            if (arr[i] > arr[i + 1])
            {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                changed = true;
            }
        }
        if (!changed) break;
        right--;
        changed = false;
        for (int i = right; i > left; i--)
        {
            if (arr[i - 1] > arr[i])
            {
                int temp = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = temp;
                changed = true;
            }
        }
        if (!changed) break;
        left++;
    }
}

void bubble_sort_count(vector<int> &arr, Operations &ops)
{
    for (int right = int(arr.size()) - 1; right > 0; right--)
    {
        bool changed = false;
        for (int i = 0; i < right; i++)
        {
            ops.comparisons++;
            if (arr[i] > arr[i + 1])
            {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                ops.swaps++;
                changed = true;
            }
        }
        if (!changed) break;
    }
}

void shaker_sort_count(vector<int> &arr, Operations &ops)
{
    int left = 0, right = int(arr.size()) - 1;
    while (left < right)
    {
        bool changed = false;
        for (int i = left; i < right; i++)
        {
            ops.comparisons++;
            if (arr[i] > arr[i + 1])
            {
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                ops.swaps++;
                changed = true;
            }
        }
        if (!changed) break;
        right--;
        changed = false;
        for (int i = right; i > left; i--)
        {
            ops.comparisons++;
            if (arr[i - 1] > arr[i])
            {
                int temp = arr[i - 1];
                arr[i - 1] = arr[i];
                arr[i] = temp;
                ops.swaps++;
                changed = true;
            }
        }
        if (!changed) break;
        left++;
    }
}

pair<double, double> test_sorting_time(const vector<int> &data, const vector<int> &sorted)
{
    vector<int> a = data, b = data;

    auto start_bubble = chrono::high_resolution_clock::now();
    bubble_sort(a);
    auto end_bubble = chrono::high_resolution_clock::now();

    auto start_shaker = chrono::high_resolution_clock::now();
    shaker_sort(b);
    auto end_shaker = chrono::high_resolution_clock::now();

    if (a != sorted || b != sorted)
        throw logic_error("Sorting error");

    double time_bubble = chrono::duration<double, micro>(end_bubble - start_bubble).count();
    double time_shaker = chrono::duration<double, micro>(end_shaker - start_shaker).count();
    return {time_bubble, time_shaker};
}

pair<Operations, Operations> test_sorting_ops(const vector<int> &data, const vector<int> &sorted)
{
    vector<int> a = data, b = data;
    Operations bubble, shaker;
    bubble_sort_count(a, bubble);
    shaker_sort_count(b, shaker);
    if (a != sorted || b != sorted || bubble.swaps != shaker.swaps)
        throw logic_error("Sorting error");

    return {bubble, shaker};
}

void add_to_file(const double (&res)[6], int n, const string &type, ofstream &file)
{
    file << n << ";" << type;
    for (double x : res)
    {
        string s = to_string(x);
        replace(s.begin(), s.end(), '.', ',');
        file << ";" << s;
    }
    file << "\n";
}

const int TEST_RUNS = 100;

void run_tests(unsigned int seed, ofstream &file)
{
    mt19937 gen(seed);
    vector<string> types = {"random", "sorted", "reverse"};

    for (int size : {50, 100, 200, 500, 1000, 2000, 4000})
    {
        double sum[3][6] = {};
        for (int t = 0; t < TEST_RUNS; t++)
        {
            vector<int> data(size);
            generate_random_data(data, gen);
            vector<int> sorted = data;
            sort(sorted.begin(), sorted.end());

            for (int k = 0; k < 3; k++)
            {
                if (k == 1) data = sorted;
                if (k == 2) reverse(data.begin(), data.end());

                auto time = test_sorting_time(data, sorted);
                auto [bubble, shaker] = test_sorting_ops(data, sorted);

                double res[6] = {
                    time.first, time.second,
                    double(bubble.comparisons), double(shaker.comparisons),
                    double(bubble.swaps), double(shaker.swaps)
                };

                for (int j = 0; j < 6; j++)
                    sum[k][j] += res[j];
            }
        }

        for (int k = 0; k < 3; k++)
        {
            for (double &x : sum[k]) x /= TEST_RUNS;
            file << seed << ";";
            add_to_file(sum[k], size, types[k], file);
        }
    }
}

int main()
{
    try
    {
        string input;
        cout << "Seed (Enter = auto): ";
        getline(cin, input);

        unsigned int seed;
        if (input.empty())
            seed = time(nullptr);
        else
            seed = stoul(input);

        ofstream file("sorting.csv");
        string header = "seed;size;type;bubble_mks;shaker_mks;bubble_cmp;shaker_cmp;"
                        "bubble_swaps;shaker_swaps\n";
        file << header;

        run_tests(seed, file);
        return 0;
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
        return 1;
    }
}
