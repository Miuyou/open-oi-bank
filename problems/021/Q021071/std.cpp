#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
vector<int> a[N], big[N];
long long sum[N], v[N], last[N];
int main()
{
    int n, g, q, m = 0;
    cin >> n >> g >> q;
    for (int i = 1; i <= g; ++i)
    {
        int s;
        cin >> s;
        a[i].resize(s);
        for (int &u : a[i])
            cin >> u;
        m += s;
    }
    int b = sqrt(m);
    for (int i = 1; i <= g; ++i)
        if ((int)a[i].size() > b)
            for (int u : a[i])
                big[u].push_back(i);
    while (q--)
    {
        int op, i, x;
        cin >> op >> i;
        if (op == 1)
        {
            cin >> x;
            if ((int)a[i].size() > b)
                sum[i] += x;
            else
                for (int u : a[i])
                    v[u] += x;
        }
        else
        {
            long long s = v[i];
            for (int j : big[i])
                s += sum[j];
            cout << s - last[i] << "\n";
            last[i] = s;
        }
    }
}
