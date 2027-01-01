#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int l, r;
    long long w;
} a[N];
int top;
long long ans;

void join(int p, int t)
{
    cout << t << " " << a[p].l << " " << a[p].r << " " << a[p + 1].r << "\n";
    a[p].r = a[p + 1].r;
    a[p].w += a[p + 1].w;
    ans += a[p].w;
    if (p + 1 < top)
        a[p + 1] = a[top];
    --top;
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long w;
        cin >> w;
        a[++top] = {i, i, w};
        while (top >= 2)
        {
            if (top >= 3 && a[top - 2].w <= a[top - 1].w + a[top].w)
            {
                if (a[top - 2].w < a[top].w)
                    join(top - 2, i);
                else
                    join(top - 1, i);
            }
            else if (a[top - 1].w <= a[top].w)
                join(top - 1, i);
            else
                break;
        }
    }
    while (top > 1)
        join(top - 1, n + 1);
    cout << ans << "\n";
}
