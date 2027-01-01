"""仅用本版所附文件生成阅读页。使用 Python 3.10 及以上版本。"""
import argparse
import hashlib
import json
import re
from pathlib import Path

if __package__:
    from .reader import check, packed, render_reader, source
else:
    from reader import check, packed, render_reader, source


ROOT = Path(__file__).resolve().parent.parent
LICENSE_FILES = ("LICENSE.md", "NOTICE.md", "LICENSES/MIT.txt", "LICENSES/CC-BY-SA-4.0.txt",
                 "web/vendor/katex/LICENSE", "LICENSES/KaTeX-fonts.txt")


def load(root):
    def read(name):
        return json.loads((root / name).read_bytes())

    repo = read("repository.json")
    check(repo["scope"] == "self_test" and repo["licenses"] == {"code": "MIT", "content": "CC-BY-SA-4.0"},
          "阅读版的用途或许可不符")
    for path, expected in repo["sha256"].items():
        check(not Path(path).is_absolute() and ".." not in Path(path).parts and
              hashlib.sha256((root / path).read_bytes()).hexdigest() == expected, f"索引或资源变化 {path}")
    index = read("curriculum/索引.json")
    order = index.pop("order")
    check(len(order) == len(set(order)) == repo["count"], "题号重复或数量不符")
    index.update(scope=repo["scope"], snapshot=repo["version"], items={}, learning=read("curriculum/知识树.json"),
                 reading=(root / "curriculum/初赛基础.md").read_text(encoding="utf-8"),
                 contributing=(root / "CONTRIBUTING.md").read_text(encoding="utf-8"))
    index["licenses"] = {
        "KaTeX.txt" if f.endswith("/LICENSE") else Path(f).name: (root / f).read_text(encoding="utf-8")
        for f in LICENSE_FILES
    }
    cards = {}
    for path in repo["catalog"]:
        check(re.fullmatch(r"catalog/[0-9]{3}\.json", path) and path in repo["sha256"], path)
        for card in read(path)["problems"]:
            q = card["id"]
            check(q not in cards and path == f"catalog/{q[1:4]}.json", f"{q} 题号重复或分片错误")
            check(card["rights"] == "cleared" and card["release"] == repo["scope"]
                  and card["credit"] == repo["credit"] and card["licenses"] == repo["licenses"],
                  f"{q} 的授权与版本不一致")
            cards[q] = card
    check(cards.keys() == set(order), "目录与题卡不符")
    pages = {}
    for q in order:
        c = cards[q]
        k, core = c["primary_topic"], c["core"]
        check(k in index["topics"] and cards[core]["core"] == core, f"{q} 去向错误")
        _, fields = source(c, root)
        pages.setdefault(k, {})[q] = [*fields, c["hint"]]
        index["items"][q] = dict(name=c["title"], k=k, core=core, v=c["revision"], same=c["same"],
                                 prior=c["prior"], hasAssessment=c["has_assessment"])
    return index, {key: packed(chapter) for key, chapter in pages.items()}


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--site", type=Path, help="另存静态站点，需指定新目录")
    args = cli.parse_args()
    render_reader(ROOT / "index.html", *load(ROOT), site=args.site)
