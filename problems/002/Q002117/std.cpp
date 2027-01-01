#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], s[N];
int main()
{
    int n, q, b;
    cin >> n >> q >> b;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s[i] = s[i - 1] ^ a[i];
    }
    while (q--)
    {
        int l, r, p, k;
        scanf("%d%d%d%d", &l, &r, &p, &k);
        int x = s[r] ^ s[l - 1] ^ a[p] ^ k;
        printf("%d\n", x <= b && x != a[p] ? x : -1);
    }
}
