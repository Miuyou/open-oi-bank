#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int n, cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int v = a[(n + 1) / 2];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] >= v)
        {
            ans += a[i];
            cnt++;
        }
    }
    cout << cnt << " " << ans;
}
