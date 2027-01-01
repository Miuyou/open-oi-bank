#include <bits/stdc++.h>
using namespace std;
struct Axis
{
    int id, pos, step, len;
    int at(int i) const
    {
        return pos + (i - 1) * step;
    }
    void flip()
    {
        pos = at(len);
        step = -step;
    }
    void cut(int i, int k)
    {
        pos = at(i);
        len = k;
    }
};
struct Window
{
    Axis row, col;
    void rotate_right()
    {
        swap(row, col);
        col.flip();
    }
    void crop(int i, int j, int h, int w)
    {
        row.cut(i, h);
        col.cut(j, w);
    }
    void query(int i, int j) const
    {
        int v[2];
        v[row.id] = row.at(i);
        v[col.id] = col.at(j);
        cout << v[0] << " " << v[1] << "\n";
    }
};
int main()
{
    int h, w, n, q;
    cin >> h >> w >> n >> q;
    Window start = {{0, 1, 1, h}, {1, 1, 1, w}};
    vector<Window> a(n + 1, start);
    while (q--)
    {
        char op;
        int x, i, j;
        cin >> op >> x;
        if (op == 'R')
            a[x].rotate_right();
        else if (op == 'M')
            a[x].col.flip();
        else
        {
            cin >> i >> j;
            if (op == 'Q')
                a[x].query(i, j);
            else
            {
                int u, v;
                cin >> u >> v;
                a[x].crop(i, j, u, v);
            }
        }
    }
}
