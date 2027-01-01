#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int w[N], b[N];
long long p[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int f;
        cin >> f >> b[i] >> w[i];
        if (f)
            g[f].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(g[i].begin(), g[i].end(), [](int x, int y)
             { return p[x] - w[x] > p[y] - w[y]; });
        long long sum = 0;
        for (int j : g[i])
        {
            p[i] = max(p[i], sum + p[j]);
            sum += w[j];
        }
        p[i] = max(p[i], sum + b[i] + w[i]);
    }
    cout << p[n];
}
