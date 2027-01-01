#include <bits/stdc++.h>
using namespace std;
const int V = 1000000;
int s[V + 10];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[x]++;
    }
    for (int i = 1; i <= V; ++i)
        s[i] += s[i - 1];
    long long ans = 0;
    for (int v = d; v + d <= V; ++v)
        ans += 1LL * (s[v] - s[v - 1]) * s[v - d] * (n - s[v + d - 1]);
    cout << ans;
}
