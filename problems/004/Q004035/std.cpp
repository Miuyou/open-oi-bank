#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct Node
{
    long long d, l, r, h;
} a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        scanf("%d", &w);
        a[i] = {w, w, w, w};
    }
    for (int i = n + 1; i < 2 * n; ++i)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        Node A = a[x], B = a[y], c;
        c.h = max({A.h, B.h, A.r + B.l});
        c.l = max(A.l, A.d + B.l);
        if (op == 1)
        {
            c.d = A.d + B.d;
            c.r = max(B.r, B.d + A.r);
        }
        else
        {
            c.d = A.d;
            c.r = max(A.r, B.l);
        }
        a[i] = c;
        printf("%lld %lld\n", c.h, c.r);
    }
}
