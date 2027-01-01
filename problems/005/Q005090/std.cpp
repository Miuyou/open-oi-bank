#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    long long w;
    int id;
    bool operator<(const node &v) const
    {
        if (w != v.w)
            return w > v.w;
        return id > v.id;
    }
};
priority_queue<node> a[2];
bool sold[N];
int main()
{
    int q, f = 1;
    long long d = 0;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        cin >> op;
        if (op != 4)
            cin >> x;
        if (op == 1)
        {
            long long w = (x - d) * f;
            a[0].push({w, i});
            a[1].push({-w, i});
        }
        else if (op == 2)
            d += x;
        else if (op == 3)
        {
            d = x - d;
            f = -f;
        }
        else
        {
            auto &h = a[f < 0];
            while (sold[h.top().id])
                h.pop();
            auto [w, j] = h.top();
            h.pop();
            sold[j] = 1;
            cout << j << " " << w + d << "\n";
        }
    }
}
