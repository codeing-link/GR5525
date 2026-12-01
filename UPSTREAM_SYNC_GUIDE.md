# 官方源同步指南

## 目录

- [概述](#概述)
- [初始配置](#初始配置)
- [同步流程](#同步流程)
- [冲突处理](#冲突处理)
- [常见场景](#常见场景)
- [最佳实践](#最佳实践)

---

## 概述

### 当前仓库配置

```
你的个人仓库: git@github.com:codeing-link/GR5525.git
官方仓库:     https://github.com/goodix-ble/GR5525.SDK.git
```

### 分支说明

- **master/main**: 主分支，保持与官方同步
- **lierda**: 开发分支，你的定制代码

### 工作流程概览

```
官方仓库 (upstream)
    ↓ fetch + merge
你的本地仓库
    ↓ push
你的远程仓库 (origin)
```

---

## 初始配置

### 1. 添加官方远程源

```bash
# 进入项目目录
cd /path/to/GR5525.SDK

# 添加官方源为upstream
git remote add upstream https://github.com/goodix-ble/GR5525.SDK.git

# 验证远程仓库配置
git remote -v
```

**预期输出**：
```
origin    git@github.com:codeing-link/GR5525.git (fetch)
origin    git@github.com:codeing-link/GR5525.git (push)
upstream  https://github.com/goodix-ble/GR5525.SDK.git (fetch)
upstream  https://github.com/goodix-ble/GR5525.SDK.git (push)
```

### 2. 获取官方源信息

```bash
# 拉取官方源的所有分支信息
git fetch upstream

# 查看官方源的分支
git branch -r | grep upstream
```

**说明**：
- `origin`: 你的GitHub仓库（可读写）
- `upstream`: 官方Goodix仓库（只读，用于同步）

---

## 同步流程

### 方式一：同步到master分支（推荐）

**适用场景**：保持master分支与官方完全一致，你的改动在lierda分支。

#### 步骤1：切换到master分支

```bash
# 确保当前工作区干净
git status

# 如果有未提交的修改，先提交或暂存
git stash

# 切换到master分支
git checkout master
```

#### 步骤2：拉取官方更新

```bash
# 拉取官方最新代码
git fetch upstream

# 查看官方有哪些更新
git log master..upstream/master --oneline
```

#### 步骤3：合并官方更新

```bash
# 合并官方master分支到本地master
git merge upstream/master

# 或者使用rebase（保持提交历史整洁）
git rebase upstream/master
```

#### 步骤4：推送到你的仓库

```bash
# 推送更新后的master到你的GitHub
git push origin master
```

#### 步骤5：同步到lierda分支

```bash
# 切换到lierda分支
git checkout lierda

# 合并master的更新到lierda
git merge master

# 如果有冲突，解决后提交
git add .
git commit -m "Merge official updates from master"

# 推送到远程
git push origin lierda
```

### 方式二：直接同步到lierda分支

**适用场景**：直接将官方更新合并到你的开发分支。

```bash
# 切换到lierda分支
git checkout lierda

# 拉取官方更新
git fetch upstream

# 合并官方master到lierda
git merge upstream/master

# 解决冲突后推送
git push origin lierda
```

---

## 冲突处理

### 识别冲突

合并时如果出现冲突：

```bash
$ git merge upstream/master
Auto-merging projects/peripheral/gpio/app_gpio/Src/main.c
CONFLICT (content): Merge conflict in projects/peripheral/gpio/app_gpio/Src/main.c
Automatic merge failed; fix conflicts and then commit the result.
```

### 查看冲突文件

```bash
# 查看有冲突的文件
git status

# 显示冲突的文件标记为 "both modified"
#	both modified:   projects/peripheral/gpio/app_gpio/Src/main.c
```

### 解决冲突

**冲突文件内容示例**：
```c
<<<<<<< HEAD
// 你的改动
void led_blink_init(void)
{
    // MSIO4和MSIO5的LED配置
=======
// 官方的改动
void gpio_init(void)
{
    // 官方的GPIO配置
>>>>>>> upstream/master
```

**解决步骤**：

1. **手动编辑冲突文件**，选择保留哪些代码：

```c
// 保留你的改动
void led_blink_init(void)
{
    // MSIO4和MSIO5的LED配置
    
    // 同时整合官方新增的功能（如果需要）
}
```

2. **标记冲突已解决**：

```bash
# 添加解决后的文件
git add projects/peripheral/gpio/app_gpio/Src/main.c

# 查看状态
git status
```

3. **完成合并**：

```bash
# 提交合并
git commit -m "Merge upstream/master: resolved conflicts in main.c"

# 推送到远程
git push origin lierda
```

### 使用合并工具

如果冲突复杂，可以使用图形化工具：

```bash
# 使用VS Code
code --diff file1 file2

# 或使用Git自带的合并工具
git mergetool
```

### 放弃合并

如果合并过程中出现问题，可以取消：

```bash
# 取消当前合并
git merge --abort

# 恢复到合并前的状态
git reset --hard HEAD
```

---

## 常见场景

### 场景1：首次同步官方更新

```bash
# 1. 添加官方源（首次）
git remote add upstream https://github.com/goodix-ble/GR5525.SDK.git

# 2. 拉取官方代码
git fetch upstream

# 3. 查看官方更新内容
git log HEAD..upstream/master --oneline

# 4. 合并到当前分支
git merge upstream/master

# 5. 推送到你的仓库
git push origin lierda
```

### 场景2：定期同步官方更新

**推荐频率**：每月或每季度检查一次

```bash
# 1. 切换到master分支
git checkout master

# 2. 拉取官方最新代码
git fetch upstream
git merge upstream/master

# 3. 推送到你的仓库
git push origin master

# 4. 更新lierda分支
git checkout lierda
git merge master
git push origin lierda
```

### 场景3：只同步特定提交

如果官方有特定的bug修复，你只想要那个提交：

```bash
# 1. 查看官方提交历史
git log upstream/master --oneline

# 2. 找到目标提交的hash（例如：abc1234）
# 3. Cherry-pick该提交
git cherry-pick abc1234

# 4. 推送
git push origin lierda
```

### 场景4：同步特定文件

只同步官方的某个文件，不影响其他：

```bash
# 从官方源checkout特定文件
git checkout upstream/master -- path/to/file.c

# 提交更改
git add path/to/file.c
git commit -m "Sync file.c from official repo"

# 推送
git push origin lierda
```

### 场景5：查看官方更新但不合并

在合并前先查看官方做了什么改动：

```bash
# 拉取最新信息
git fetch upstream

# 查看新提交
git log HEAD..upstream/master

# 查看具体改动
git diff HEAD...upstream/master

# 查看某个文件的改动
git diff HEAD...upstream/master -- path/to/file.c
```

---

## 最佳实践

### 1. 分支管理策略

```
master (或main)
  ↓
  └─ 保持与官方同步
  └─ 不做任何修改
  └─ 定期从upstream/master更新

lierda (或develop)
  ↓
  └─ 你的定制开发
  └─ 定期从master合并官方更新
  └─ 包含LED闪烁、编译脚本等修改

feature/* (可选)
  ↓
  └─ 新功能开发
  └─ 完成后合并回lierda
```

### 2. 提交前检查

```bash
# 同步前先提交本地改动
git status

# 如果有未提交的改动
git add .
git commit -m "Save work before sync"

# 或者暂存改动
git stash
# ... 执行同步 ...
git stash pop
```

### 3. 保护你的改动

**重要文件清单**（你修改过的）：
```
✅ build_gr5525.sh              # 你的编译脚本
✅ flash_gr5525.sh              # 你的烧录脚本
✅ TEST_SUMMARY.md              # 你的文档
✅ projects/peripheral/gpio/app_gpio/Src/main.c  # LED闪烁代码
```

**同步前备份**：
```bash
# 创建备份分支
git branch backup-before-sync

# 或导出补丁
git diff > my-changes.patch
```

**恢复备份**：
```bash
# 如果同步出问题，恢复到备份
git reset --hard backup-before-sync

# 或应用补丁
git apply my-changes.patch
```

### 4. 定期检查官方更新

设置提醒，定期检查官方仓库：

```bash
# 检查官方是否有更新
git fetch upstream
git log HEAD..upstream/master --oneline

# 如果有更新，查看changelog
git log upstream/master --since="1 month ago" --pretty=format:"%h - %s"
```

### 5. 使用标签标记重要版本

```bash
# 在同步官方更新前打标签
git tag -a v1.0-before-sync -m "Version before syncing official updates"

# 同步后打标签
git tag -a v1.0-after-sync -m "Version after syncing official updates"

# 推送标签到远程
git push origin --tags

# 查看所有标签
git tag -l
```

---

## 自动化脚本

### 创建同步脚本

创建 `sync_upstream.sh`：

```bash
#!/bin/bash
# sync_upstream.sh - 自动同步官方源到master和lierda分支

set -e

GREEN='\033[0;32m'
YELLOW='\033[0;33m'
RED='\033[0;31m'
NC='\033[0m'

info() { echo -e "${GREEN}[INFO]${NC} $*"; }
warn() { echo -e "${YELLOW}[WARN]${NC} $*"; }
err()  { echo -e "${RED}[ERROR]${NC} $*"; exit 1; }

# 检查工作区是否干净
if ! git diff-index --quiet HEAD --; then
    err "Working directory is not clean. Commit or stash your changes first."
fi

# 拉取官方更新
info "Fetching updates from upstream..."
git fetch upstream

# 检查是否有更新
if git log HEAD..upstream/master --oneline | grep -q .; then
    info "New updates available from upstream:"
    git log HEAD..upstream/master --oneline
else
    info "No updates from upstream."
    exit 0
fi

# 同步到master分支
info "Syncing to master branch..."
git checkout master
git merge upstream/master
git push origin master

# 同步到lierda分支
info "Syncing to lierda branch..."
git checkout lierda
git merge master

if git diff-index --quiet HEAD --; then
    git push origin lierda
    info "Sync completed successfully!"
else
    warn "Conflicts detected. Please resolve manually:"
    git status
fi
```

**使用脚本**：

```bash
# 添加执行权限
chmod +x sync_upstream.sh

# 运行同步
./sync_upstream.sh
```

---

## 故障排查

### 问题1：远程分支不存在

```bash
$ git fetch upstream
fatal: 'upstream' does not appear to be a git repository
```

**解决**：
```bash
# 重新添加upstream
git remote add upstream https://github.com/goodix-ble/GR5525.SDK.git
git fetch upstream
```

### 问题2：合并冲突太多

```bash
# 查看冲突文件数量
git status | grep "both modified" | wc -l
```

**解决**：
```bash
# 如果冲突太多，取消合并
git merge --abort

# 使用rebase代替merge（更容易逐个处理冲突）
git rebase upstream/master
```

### 问题3：推送被拒绝

```bash
$ git push origin master
! [rejected]        master -> master (non-fast-forward)
```

**解决**：
```bash
# 拉取远程改动
git pull origin master --rebase

# 或强制推送（谨慎使用）
git push origin master --force
```

### 问题4：忘记上游分支名称

```bash
# 查看upstream的所有分支
git ls-remote upstream
```

---

## 检查清单

### 同步前检查

- [ ] 本地改动已提交或暂存
- [ ] 确认当前在正确的分支上
- [ ] 备份重要改动（可选）

### 同步中检查

- [ ] fetch upstream成功
- [ ] 查看了官方更新内容
- [ ] 解决了所有合并冲突

### 同步后检查

- [ ] 编译测试通过
- [ ] 推送到远程仓库成功
- [ ] 功能测试正常（LED闪烁等）

---

## 快速参考

### 常用命令速查

```bash
# 查看远程仓库
git remote -v

# 拉取官方更新
git fetch upstream

# 查看官方新提交
git log HEAD..upstream/master --oneline

# 合并官方更新
git merge upstream/master

# 推送到你的仓库
git push origin <branch>

# 查看冲突文件
git status | grep "both modified"

# 取消合并
git merge --abort
```

### 完整同步流程（一键复制）

```bash
# 同步master分支
git checkout master && \
git fetch upstream && \
git merge upstream/master && \
git push origin master

# 同步lierda分支
git checkout lierda && \
git merge master && \
git push origin lierda
```

---

## 附录

### A. Git配置优化

```bash
# 设置合并工具
git config --global merge.tool vimdiff

# 设置diff工具
git config --global diff.tool vimdiff

# 自动清理远程分支
git config --global fetch.prune true

# 显示更友好的日志
git config --global alias.lg "log --graph --pretty=format:'%Cred%h%Creset -%C(yellow)%d%Creset %s %Cgreen(%cr) %C(bold blue)<%an>%Creset' --abbrev-commit"
```

### B. 相关资源

- [Git官方文档 - 远程仓库](https://git-scm.com/book/zh/v2/Git-%E5%9F%BA%E7%A1%80-%E8%BF%9C%E7%A8%8B%E4%BB%93%E5%BA%93%E7%9A%84%E4%BD%BF%E7%94%A8)
- [GitHub Fork同步指南](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/working-with-forks/syncing-a-fork)
- [处理合并冲突](https://git-scm.com/book/zh/v2/Git-%E5%88%86%E6%94%AF-%E5%88%86%E6%94%AF%E7%9A%84%E5%90%88%E5%B9%B6)

---

**最后更新**: 2024年11月27日  
**维护者**: codeing-link
