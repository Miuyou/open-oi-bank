#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, p, t;
    cin >> s >> p;
    size_t l = 0;
    for (size_t i = s.find(p); i != string::npos; i = s.find(p, i + 1))
    {
        if (i > l)
            t += s.substr(l, i - l);
        l = i + p.size();
    }
    t += s.substr(l);
    cout << s.size() - t.size() << "\n"
         << (t.empty() ? "EMPTY" : t);
}
