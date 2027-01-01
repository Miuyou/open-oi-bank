#include <bits/stdc++.h>
using namespace std;
struct Field
{
    int value;
    long long time;
};
struct Card
{
    Field a, b;
} p[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].a.value >> p[i].b.value;
    while (q--)
    {
        long long t;
        int i, v;
        char c;
        cin >> t >> i >> c >> v;
        Field &f = (c == 'A' ? p[i].a : p[i].b);
        if (t >= f.time)
            f = {v, t};
    }
    for (int i = 1; i <= n; ++i)
        cout << p[i].a.value << ' ' << p[i].b.value << '\n';
}
