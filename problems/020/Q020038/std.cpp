#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Object
{
    Object *field[2];
    ll value;
    int strong, weak;
};
Object pool[N], *p[N], *w[N];
int cnt, valid;
ll sum;
void keep(Object *x)
{
    if (x)
        ++x->strong;
}
void drop(Object *x)
{
    if (!x || --x->strong)
        return;
    --cnt;
    sum -= x->value;
    valid -= x->weak;
    drop(x->field[0]);
    drop(x->field[1]);
}
void point(int i, Object *x)
{
    keep(x);
    drop(p[i]);
    p[i] = x;
}
void remember(int i, Object *x)
{
    if (w[i] && w[i]->strong)
    {
        --w[i]->weak;
        --valid;
    }
    w[i] = x;
    if (x)
    {
        ++x->weak;
        ++valid;
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int t = 1; t <= q; ++t)
    {
        char op;
        int i, j, k;
        cin >> op >> i;
        if (op != 'D')
            cin >> j;
        if (op == 'D')
            point(i, nullptr);
        else if (op == 'N')
        {
            ll x;
            cin >> k >> x;
            Object *u = &pool[t];
            u->field[0] = p[j];
            u->field[1] = p[k];
            keep(p[j]);
            keep(p[k]);
            u->value = x;
            ++cnt;
            sum += x;
            point(i, u);
        }
        else if (op == 'C')
            point(i, p[j]);
        else if (op == 'W')
            remember(i, p[j]);
        else if (op == 'L')
            point(i, w[j] && w[j]->strong ? w[j] : nullptr);
        else
        {
            cin >> k;
            point(i, p[j] ? p[j]->field[k - 1] : nullptr);
        }
        cout << cnt << " " << sum << " " << valid << "\n";
    }
}
