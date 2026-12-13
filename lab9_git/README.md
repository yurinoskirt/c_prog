

## 1. Начальная настройка репозитория и окружения

1. Склонировал удалённый репозиторий `c_prog` с GitHub, создал корневой `README.md`, сделал первый коммит (`7379a6e`) и переименовал основную ветку в `main`.
2. Настроил глобальные параметры Git: имя пользователя (`Alex`), email, текстовый редактор (`nano`) и алиас `git lol` для компактного вывода графа коммитов (`log --oneline --graph --all`).
3. Создал директорию `lab9_git` и файл отчёта `README.md`.
4. **Проверка `git status`:** репозиторий находится на ветке `main`, папка `lab9_git/` отображается как неотслеживаемая (`Untracked files`).

![Начальная настройка Git](img/step1.png)

---

## 2. Базовый цикл работы: `add`, `commit`, `status`, `log`

1. Проверил историю коммитов командой `git log` — отобразился стартовый коммит `first commit`.
2. Создал файл `sort.c` с функцией сортировки. После `git add sort.c` команда `git status` показала файл зелёным в секции `Changes to be committed` (`new file: sort.c`).
3. Зафиксировал файл в репозитории (`git commit -m "add sort.c"`, хэш `d9da9c1`). После коммита `git status` сообщил, что локальная ветка опережает `origin/main` на 1 коммит.
4. Добавил первый комментарий в `sort.c` — `git status` отобразил файл красным в секции `Changes not staged for commit` (`modified: sort.c`).

![Создание и первый коммит sort.c](img/step2.png)

5. Проиндексировал первый комментарий (`git add sort.c`), после чего добавил в `sort.c` второй комментарий **без** повторного `git add` и выполнил `git commit -m "add 1 comment"` (`3152097`).
6. **Что показали `git status` и `git log`:** в коммит попало только изменение, находившееся в индексе (`Staging Area`), а второй комментарий остался в рабочей директории как `modified: sort.c` (неотслеживаемое в индексе изменение). В `git log` отобразились 3 коммита.

![Работа со Staging Area и коммитами](img/step3.png)

---

## 3. Работа с ветками (`branch`, `switch`, `diff`)

1. Проиндексировал и закоммитил второй комментарий (`51a8d16`), после чего отправил изменения ветки `main` на GitHub (`git push -u origin main`).
2. Создал ветку `mybranch` (`git branch mybranch`) и переключился на неё (`git switch mybranch`). В выводе `git status` строка `On branch main` сменилась на `On branch mybranch`.
3. В ветке `mybranch` создал файл `file1.txt` с именем автора и закоммитил его (`c54a8b4`). Граф `git lol` показал, что `HEAD -> mybranch` опережает `main` на один коммит.

![Создание ветки mybranch и коммит file1.txt](img/step4.png)

4. Вернулся на ветку `main` (`git switch main`). Команда `git log --oneline --graph` показала только историю `main` (без коммита из `mybranch`).
5. Создал в `main` файл `file2.txt` и закоммитил его (`62f5678`). Команда `git lol` (`--all`) показала расхождение веток `main` и `mybranch` от общего предка `51a8d16`.
6. Снова переключился на `mybranch`: команда `ls` показала, что `file2.txt` пропал из рабочей директории (так как он существует только в истории ветки `main`), а `file1.txt` вернулся.
7. Сравнил ветки командой `git diff mybranch main` — Git показал различие между ветками: удаление `file1.txt` (`-alex`) и добавление `file2.txt` (`+main file`).

![Расхождение веток и сравнение через git diff](img/step5.png)
---

## 4. Сравнение изменений (`git diff`) и откат (`git restore`)

1. В ветке `mybranch` добавил в `sort.c` функцию `main()` с массивом `{4, 2, 0}` и вызовом сортировки.
2. До индексации команда `git diff` показала добавленные строки между рабочей директорией и `Staging Area`, а `git diff --staged` вернула пустой вывод. После `git add sort.c` вывод `git diff` стал пустым, а все изменения отобразились в `git diff --staged`.

![Сравнение git diff и git diff --staged](img/step6.png)

3. Удалил число `0` из массива (`{4, 2}`), не выполняя `git add`. В этот момент существовали три разные версии `sort.c`: в коммите (без `main()`), в индексе (`{4, 2, 0}`) и в рабочей директории (`{4, 2}`).
4. Команда `git diff` показала изменение `-{4, 2, 0}` на `+{4, 2}`, `git diff --staged` — версию из индекса, а `git status` отобразил `sort.c` дважды: зелёным в `Changes to be committed` и красным в `Changes not staged for commit`.

![Три состояния файла в git status](img/step7.png)

5. Отменил индексацию командой `git restore --staged sort.c` (изменения остались на диске), затем проиндексировал итоговый вариант и закоммитил его (`bb5b8e7`).
6. Добавил в `main()` строку `printf("hello git\n");` и проверил содержимое через `cat sort.c`.

![Коммит main() и добавление отладочного вывода](img/step8.png)

7. Команда `git status` отметила `sort.c` как `modified`. Откатил несохранённую правку к состоянию последнего коммита командой `git restore sort.c` — проверка через `cat sort.c` подтвердила, что строка `printf` удалена. Отправил коммиты ветки `mybranch` на GitHub (`git push`).

![Откат изменений через git restore и отправка на GitHub](img/step9.png)

---

## 5. Ветки и быстрое слияние (`ff-merge`)

1. В ветке `main` создал файл `greeting.txt` (`8f7f566`), затем записал в него слово `hello` и закоммитил (`20204fc`).
2. Создал ветку `feature/uppercase` и переключился на неё (`git switch feature/uppercase`). В `git status` отобразилась активная ветка `feature/uppercase`.
3. Изменил содержимое `greeting.txt` на `HELLO`, закоммитил (`603fb75`) и проверил список веток (`git branch`) и общий граф (`git lol`) — ветка `feature/uppercase` опережает `main` на один коммит.

![Создание ветки feature/uppercase и коммит изменений](img/step10.png)

4. Вернулся на ветку `main` (`git switch main`): `cat greeting.txt` вывел `hello`, а `git diff main feature/uppercase` показал замену `-hello` на `+HELLO`.
5. Выполнил `git merge feature/uppercase`: так как в `main` не было новых коммитов, Git применил быструю перемотку (`Fast-forward`), после чего `cat greeting.txt` вывел `HELLO`. Удалил ветку `feature/uppercase` командой `git branch -d`.
6. Выполнил слияние ветки `mybranch` в `main` (`git merge mybranch`) — Git автоматически объединил параллельные изменения из обеих веток.

![Fast-forward merge и слияние ветки mybranch](img/step11.png)

7. Проверил итоговый граф веток командой `git lol` (сформирован коммит слияния `9c63f63`) и отправил обновлённую ветку `main` на GitHub (`git push`).

![Итоговый граф коммитов и отправка на GitHub](img/step12.png)
