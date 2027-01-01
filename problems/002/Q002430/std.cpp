#include <bits/stdc++.h>
using namespace std;
int parentId[200005];
string nameOf[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    map<pair<int, string>, int> child;
    parentId[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        cin >> parentId[i] >> nameOf[i];
        child[{parentId[i], nameOf[i]}] = i;
    }
    int pos = 1, last = 0;
    while (q--)
    {
        string op;
        cin >> op;
        if (op == "pwd")
        {
            vector<int> path;
            for (int p = pos; p != 1; p = parentId[p])
                path.push_back(p);
            if (path.empty())
                cout << '/';
            while (!path.empty())
            {
                cout << '/' << nameOf[path.back()];
                path.pop_back();
            }
            cout << '\n';
            continue;
        }
        string x;
        cin >> x;
        int to = 0;
        if (x == "..")
            to = parentId[pos];
        else if (x == "-")
            to = last;
        else
        {
            auto it = child.find({pos, x});
            if (it != child.end())
                to = it->second;
        }
        if (to)
        {
            last = pos;
            pos = to;
        }
    }
}
