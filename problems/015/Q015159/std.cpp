#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 19;
struct Node
{
    int id, v, cnt;
};
Node a[N];
void pull(int p)
{
    Node x = a[p * 2], y = a[p * 2 + 1];
    a[p].id = (x.v >= y.v ? x.id : y.id);
    a[p].v = abs(x.v - y.v);
    a[p].cnt = x.cnt + y.cnt + (x.v == y.v);
}
int main()
{
    int h, q;
    cin >> h >> q;
    int n = 1 << h;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[n + i - 1] = {i, x, 0};
    }
    for (int i = n - 1; i; --i)
        pull(i);
    while (q--)
    {
        int p, x;
        cin >> p >> x;
        p += n - 1;
        a[p].v = x;
        for (p /= 2; p; p /= 2)
            pull(p);
        cout << a[1].id << " " << a[1].v << " " << a[1].cnt << "\n";
    }
}
