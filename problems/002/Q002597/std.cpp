#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int s[N * 4], L, R, k;
bool tag[N * 4];
char a[N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        s[p] = a[l] - '0';
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
void flip(int p, int len)
{
    s[p] = len - s[p];
    tag[p] ^= 1;
}
void down(int p, int l, int r)
{
    if (!tag[p])
        return;
    int mid = (l + r) / 2;
    flip(p * 2, mid - l + 1);
    flip(p * 2 + 1, r - mid);
    tag[p] = 0;
}
void change(int p, int l, int r)
{
    if (L <= l && r <= R)
    {
        flip(p, r - l + 1);
        return;
    }
    down(p, l, r);
    int mid = (l + r) / 2;
    if (L <= mid)
        change(p * 2, l, mid);
    if (R > mid)
        change(p * 2 + 1, mid + 1, r);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
int get(int p, int l, int r)
{
    if (r < L || l > R)
        return 0;
    if (L <= l && r <= R && s[p] < k)
    {
        k -= s[p];
        return 0;
    }
    if (l == r)
        return l;
    down(p, l, r);
    int mid = (l + r) / 2, x = get(p * 2, l, mid);
    if (x)
        return x;
    return get(p * 2 + 1, mid + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    scanf("%s", a + 1);
    build(1, 1, n);
    while (q--)
    {
        int op;
        scanf("%d%d%d", &op, &L, &R);
        if (op == 1)
            change(1, 1, n);
        else
        {
            scanf("%d", &k);
            printf("%d\n", get(1, 1, n));
        }
    }
}
