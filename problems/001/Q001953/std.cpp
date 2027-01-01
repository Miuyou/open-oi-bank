#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
int main()
{
    int n, q;
    cin >> n >> q;
    long long tot = 0, rep = 0;
    for (int i = 2; i <= n / i; ++i)
    {
        if (cnt[i])
            continue;
        for (int j = i * i; j <= n; j += i)
        {
            if (cnt[j])
                ++rep;
            ++cnt[j];
            ++tot;
        }
    }
    cout << tot << ' ' << rep << '\n';
    while (q--)
    {
        int x;
        scanf("%d", &x);
        printf("%d\n", cnt[x]);
    }
}
