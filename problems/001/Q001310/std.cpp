#include <bits/stdc++.h>
using namespace std;
map<vector<int>, int> table;

int main()
{
    int d, q;
    cin >> d >> q;
    vector<int> len(d), x(d);
    for (int i = 0; i < d; ++i)
        cin >> len[i];
    long long sum = 0;
    while (q--)
    {
        for (int i = 0; i < d; ++i)
            cin >> x[i];
        int v;
        cin >> v;
        sum -= table[x];
        if (v == 0)
            table.erase(x);
        else
            table[x] = v;
        sum += v;
        cout << table.size() << ' ' << sum << '\n';
    }
}
