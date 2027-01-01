#include <bits/stdc++.h>
using namespace std;
struct Record
{
    int key, id;
};
bool earlier(const Record &x, const Record &y)
{
    return x.key < y.key;
}
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    vector<Record> a(n), b(m);
    for (Record &x : a)
        cin >> x.key >> x.id;
    for (Record &x : b)
        cin >> x.key >> x.id;
    int i = 0, j = 0, pairs = 0;
    while (i < n && j < m)
    {
        if (a[i].key < b[j].key)
            ++i;
        else if (a[i].key > b[j].key)
            ++j;
        else
        {
            ++pairs;
            ++i;
            ++j;
        }
    }
    int all = n + m, need = all - pairs;
    cout << all << " " << need << "\n";
    if (c < need)
    {
        cout << "NONE\n";
        return 0;
    }
    vector<Record> out(c >= all ? all : need);
    auto last = out.begin();
    if (c >= all)
    {
        cout << "std::merge";
        last = std::merge(a.begin(), a.end(), b.begin(), b.end(), out.begin(), earlier);
    }
    else
    {
        cout << "std::set_union";
        last = std::set_union(a.begin(), a.end(), b.begin(), b.end(), out.begin(), earlier);
    }
    for (auto it = out.begin(); it != last; ++it)
        cout << " " << it->id;
    cout << "\n";
}
