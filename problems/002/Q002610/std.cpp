#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
char s[N];
struct node
{
    long long a, b, ab, ba, aba;
} t[N * 4];
node make(char c)
{
    return {c == 'A', c == 'B', 0, 0, 0};
}
node merge(node x, node y)
{
    node z;
    z.a = x.a + y.a;
    z.b = x.b + y.b;
    z.ab = x.ab + y.ab + x.a * y.b;
    z.ba = x.ba + y.ba + x.b * y.a;
    z.aba = x.aba + y.aba + x.a * y.ba + x.ab * y.a;
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = make(s[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void change(int p, int l, int r, int x, char c)
{
    if (l == r)
    {
        t[p] = make(c);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, c);
    else
        change(p * 2 + 1, mid + 1, r, x, c);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return merge(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    scanf("%s", s + 1);
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            char c;
            scanf(" %c", &c);
            change(1, 1, n, x, c);
        }
        else
        {
            scanf("%d", &y);
            printf("%lld\n", query(1, 1, n, x, y).aba);
        }
    }
}
