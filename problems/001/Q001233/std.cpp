#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<vector<int>> a;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        if (k > (int)a.size())
            a.resize(k);
        for (int j = 0; j < k; ++j)
        {
            int x;
            cin >> x;
            a[j].push_back(x);
        }
    }
    cout << a.size() << "\n";
    for (auto &v : a)
    {
        cout << v.size();
        for (int j = v.size() - 1; j >= 0; --j)
            cout << " " << v[j];
        cout << "\n";
    }
}
