#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;

int a[N], p[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x] = i;
    }
    int ans = 1;
    for (int i = 1; i < n; ++i)
        if (p[a[i]] == p[a[i + 1]] + 1)
            ans = ans * 2 % 998244353;
    cout << ans;
}
