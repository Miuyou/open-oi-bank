#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int cnt[N];
int main()
{
    int n, d = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        cnt[x]++;
        d = max(d, x);
    }
    long long ans = 1;
    int v = 1;
    for (int i = 1; i <= d; ++i)
    {
        v = v * 2 % P;
        for (int j = 0; j < cnt[i]; ++j)
        {
            if (!v)
            {
                cout << 0;
                return 0;
            }
            ans = ans * v % P;
            v--;
        }
    }
    cout << ans;
}
