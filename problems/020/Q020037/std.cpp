#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Object
{
    ll value;
    int cnt, slot;
    bool live;
};
Object pool[N], *p[N], *cell[N];
int num;
ll sum;
void point(int i, Object *x)
{
    Object *y = p[i];
    if (y && y->live)
    {
        --y->cnt;
        --num;
        sum -= y->value;
    }
    p[i] = x;
    if (x && x->live)
    {
        ++x->cnt;
        ++num;
        sum += x->value;
    }
}
void destroy(Object *x)
{
    if (!x || !x->live)
        return;
    num -= x->cnt;
    sum -= x->cnt * x->value;
    cell[x->slot] = nullptr;
    x->live = false;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int k = 1; k <= q; ++k)
    {
        char op;
        int i, j;
        ll x;
        cin >> op >> i;
        if (op == 'N')
        {
            cin >> j >> x;
            destroy(cell[j]);
            pool[k] = {x, 0, j, true};
            cell[j] = &pool[k];
            point(i, cell[j]);
        }
        else if (op == 'C')
        {
            cin >> j;
            point(i, p[j]);
        }
        else if (op == 'W')
        {
            cin >> x;
            if (p[i] && p[i]->live)
            {
                sum += p[i]->cnt * (x - p[i]->value);
                p[i]->value = x;
            }
        }
        else
            destroy(p[i]);
        cout << num << " " << sum << "\n";
    }
}
