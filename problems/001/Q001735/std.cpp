#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i + 1] = s[i] + x;
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld\n", s[r] - s[l] + (l > r ? s[n] : 0));
    }
}
