#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    int g = gcd(n, k);
    long long ans = 0;
    for (int i = 0; i < g; ++i)
    {
        int t = 0;
        for (int j = i; j < n; j += g)
            b[++t] = a[j];
        sort(b + 1, b + t + 1);
        int mid = b[(t + 1) / 2];
        for (int j = 1; j <= t; ++j)
            ans += abs(b[j] - mid);
    }
    cout << ans;
}
