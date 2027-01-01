#include <bits/stdc++.h>
using namespace std;
struct node
{
    int p, d, id;
    bool operator<(const node &b) const
    {
        if (p != b.p)
            return p < b.p;
        if (d != b.d)
            return d > b.d;
        return id > b.id;
    }
};
int main()
{
    int q;
    cin >> q;
    priority_queue<node> a;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            int p, d;
            cin >> p >> d;
            a.push({p, d, i});
        }
        else if (a.empty())
            puts("0");
        else
        {
            printf("%d\n", a.top().id);
            a.pop();
        }
    }
}
