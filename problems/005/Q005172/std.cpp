#include <bits/stdc++.h>
using namespace std;
unordered_map<string, vector<int>> id;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            string s;
            cin >> s;
            auto &a = id[s];
            if (a.empty() || a.back() != i)
                a.push_back(i);
        }
    }
    while (q--)
    {
        int l, r;
        string s;
        cin >> l >> r >> s;
        auto it = id.find(s);
        if (it == id.end())
        {
            puts("0");
            continue;
        }
        auto &a = it->second;
        cout << upper_bound(a.begin(), a.end(), r) - lower_bound(a.begin(), a.end(), l) << "\n";
    }
}
