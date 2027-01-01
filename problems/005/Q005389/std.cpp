#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 19;
int a[N], p[N], cnt[N];
int main()
{
    int k;
    cin >> k;
    int n = 1 << k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[n + i - 1] = i;
    }
    for (int i = n - 1; i; --i)
    {
        int x = p[i * 2], y = p[i * 2 + 1];
        p[i] = a[x] >= a[y] ? x : y;
        cnt[p[i]]++;
    }
    cout << p[1] << " " << p[2] + p[3] - p[1] << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d ", cnt[i]);
}
