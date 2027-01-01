#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<long long> v[N];
int p[N], w[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
        scanf("%d%d", &p[i], &w[i]);
    for (int i = n; i >= 1; --i)
    {
        sort(v[i].begin(), v[i].end(), greater<long long>());
        int j = 0;
        for (auto t : v[i])
            f[i] = max(f[i], t + (++j));
        if (i > 1)
            v[p[i]].push_back(f[i] + w[i]);
    }
    cout << f[1];
}
