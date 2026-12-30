# 简易音乐播放器（C 语言）

本项目按作业文档实现歌曲管理功能，使用单向链表保存歌曲、队列保存待播放歌曲、栈保存播放历史。程序在终端运行，不播放音频文件。

## 功能

- 添加、显示、查找、删除和修改歌曲
- 按歌曲名称排序
- 将歌曲加入播放队列、查看队列、清空队列并播放下一首
- 随机选择歌曲并加入队列
- 查看播放历史
- 退出时释放链表、队列和栈占用的内存

歌曲字段为名称、歌手和专辑。名称用于查找和删除；同名歌曲会按链表顺序匹配第一首。

## 编译与运行

需要已安装 GCC 或 Clang。进入本目录后运行：

```sh
gcc -std=c11 -Wall -Wextra -pedantic music_player.c -o music_player
./music_player
```

Windows MinGW GCC 可运行：

```powershell
gcc -std=c11 -Wall -Wextra -pedantic music_player.c -o music_player.exe
.\music_player.exe
```

## 推送到自己的远端仓库

在本目录初始化并提交：

```sh
git init
git add README.md music_player.c
git commit -m "实现简易音乐播放器歌曲管理"
git branch -M main
git remote add origin <你的仓库地址>
git push -u origin main
```

把 `<你的仓库地址>` 换成你在 GitHub、Gitee、GitCode 或 GitLab 新建仓库提供的 HTTPS 或 SSH 地址。完成推送后，作业提交的就是该仓库页面地址。
