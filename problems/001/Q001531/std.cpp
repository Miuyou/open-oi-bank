#include <bits/stdc++.h>
using namespace std;
const int K = 100000;
int a[K + 1], b[K + 1];
int main()
{
    int n, x;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &x);
        a[x]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &x);
        b[x]++;
    }
    int j = 0, ans = 0;
    for (int i = 0; i <= K; ++i)
    {
        while (a[i] && j < i)
        {
            int t = min(a[i], b[j]);
            ans += t;
            a[i] -= t;
            b[j] -= t;
            if (!b[j])
                j++;
        }
    }
    cout << ans;
}
