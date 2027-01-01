#include <bits/stdc++.h>
using namespace std;
using Row = vector<long long>;
long long a, b, c;

void work(Row &row, int d, char mode)
{
    if (mode == 'R')
    {
        for (auto &x : row)
        {
            x += d;
            a += x;
        }
    }
    else
    {
        for (auto x : row)
        {
            x += d;
            a += x;
        }
    }
    for (auto x : row)
        b += x;
}
int main()
{
    int n, m, d;
    char outer, inner;
    cin >> n >> m >> d >> outer >> inner;
    vector<Row> table(n, Row(m));
    for (auto &row : table)
        for (auto &x : row)
            cin >> x;
    if (outer == 'R')
    {
        for (auto &row : table)
            work(row, d, inner);
    }
    else
    {
        for (auto row : table)
            work(row, d, inner);
    }
    for (const auto &row : table)
        for (auto x : row)
            c += x;
    cout << a << ' ' << b << ' ' << c;
}
