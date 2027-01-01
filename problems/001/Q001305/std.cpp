#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
char a[N];
int len[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        a[i] = x ? 'a' + x - 1 : '\0';
    }
    a[n + 1] = '\0';
    for (int i = n; i >= 1; --i)
        len[i] = a[i] ? 1 + len[i + 1] : 0;
    while (q--)
    {
        int p;
        scanf("%d", &p);
        printf("%d %d\n", len[p], p + len[p]);
    }
}
