[← Все занятия](https://github.com/Resolushh/Hardware-architecture/tree/main)　 /　 Практическая работа 11

# Настройки BIOS и UEFI

[Практическая работа](https://github.com/Resolushh/Hardware-architecture/tree/practice_11)　·　[Исходный отчёт](homework.md)

# Практическая работа по BIOS и UEFI

Работал в [симуляторе Lenovo](https://download.lenovo.com/bsco/index.html). Настройки безопасности проверял на ThinkPad P16 Gen 2, питание и SATA на ThinkCentre M920s. Для Fast Boot, журнала событий и последнего задания использовал ThinkCentre M90s Gen 5.

## 1. Аппаратная виртуализация

На ThinkPad в разделе `Security` открыл `Virtualization`. У `Intel(R) Virtualization Technology` уже стояло `On`. На ThinkCentre этот пункт находится в `CPU Setup` раздела `Advanced`. VT-x дает виртуальным машинам аппаратную поддержку.

![Аппаратная виртуализация включена на ThinkCentre M90s Gen 5](screenshots/lesson_11/01-virtualization.jpg)

## 2. TPM и BitLocker

В разделе `Security` на ThinkPad открыл `Security Chip`. `TPM 2.0` уже был включен. Перезагрузка не потребовалась.

При отключении TPM BitLocker может запросить ключ восстановления.

![TPM 2.0 включен на ThinkCentre M90s Gen 5](screenshots/lesson_11/02-tpm.jpg)

## 3. Восстановление питания

В разделе `Power` нашел `After Power Loss`. На M920s по умолчанию стояло `Last State`. Для проверки выбрал `Power On`, затем вернул `Last State`.

* При `Power Off` компьютер останется выключенным.
* При `Power On` он сам включится, когда вернется питание.
* При `Last State` он включится, только если работал до отключения питания.

Для сервера в удаленной стойке поставил бы `Power On`, чтобы его не пришлось включать вручную.

![Включение после возврата питания](screenshots/lesson_11/03-power-on.jpg)

![Last State на ThinkCentre M90s Gen 5](screenshots/lesson_11/03-last-state.jpg)

## 4. Secure Boot

На ThinkPad в разделе `Security` открыл `Secure Boot`. Выключил его и включил обратно. Предупреждения не было. При выключенном Secure Boot в строке `Secure Boot Mode` осталось `User Mode`, а в `Secure Boot Key State` стояло `Standard Mode`.

Secure Boot может помешать загрузке диагностической флешки с неподписанным загрузчиком или запуску Linux с неподписанным ядром.

![Secure Boot выключен](screenshots/lesson_11/04-secure-boot-off.jpg)

![Secure Boot снова включен](screenshots/lesson_11/04-secure-boot-on.jpg)

## 5. Fast Boot и F12

На M90s Gen 5 в разделе `Startup` у `Fast Boot` стояло `Enabled`. Выключил его и нажал F12. Затем включил обратно и еще раз нажал F12. Оба раза симулятор оставался в Setup. `USB Boot Support` был включен.

При быстрой загрузке BIOS может пропустить флешку, и тогда ее не будет в меню F12.

![Fast Boot выключен](screenshots/lesson_11/05-fast-boot-off.jpg)

![Fast Boot снова включен](screenshots/lesson_11/05-fast-boot-on.jpg)

## 6. Пароль при включении

В разделе `Security` на ThinkPad открыл `Password` и задал `Boot1234` в пункте `Power-On Password`. Вместо `Disabled` появилось `Enabled`. Нажал F10 и подтвердил сохранение. Симулятор остался в Setup, запроса пароля не было.

При повторном открытии формы поля для текущего пароля не было, а сохранить пустой новый пароль не получилось. После обновления страницы статус снова стал `Disabled`. На самом ThinkPad для снятия пароля вводят текущий пароль, а поля нового оставляют пустыми.

`Power-On Password` нужен при включении компьютера. `Supervisor Password` защищает настройки BIOS от изменений.

![Учебный пароль установлен](screenshots/lesson_11/06-password-enabled.jpg)

![Подтверждение сохранения через F10](screenshots/lesson_11/06-save-password.jpg)

![Статус пароля после обновления страницы](screenshots/lesson_11/06-password-after-reload.jpg)
В текстовом режиме M90s Gen 5 вместо полей для пароля появилось сообщение `Emulator No Support`.

![Сообщение в текстовом режиме M90s Gen 5](screenshots/lesson_11/06-text-mode-password.jpg)

## 7. Режим контроллера SATA

На M920s в разделе `Devices` открыл `ATA Drive Setup`. В списке `Configure SATA as` были `AHCI`, `RAID` и `Intel(R) RST with Intel(R) Optane`. Переключил `AHCI` на `RAID`. Симулятор предупредил, что при отключении дисков массива компьютер может перестать загружаться. Подтвердил выбор и вернул `AHCI`.

Без драйвера для нового режима SATA Windows может не загрузиться.

![Исходный режим AHCI](screenshots/lesson_11/07-ahci.jpg)

![Доступные режимы SATA](screenshots/lesson_11/07-sata-modes.jpg)

![Предупреждение при выборе RAID](screenshots/lesson_11/07-raid-warning.jpg)

![Режим AHCI восстановлен](screenshots/lesson_11/07-ahci-restored.jpg)

## 8. Журнал событий

На M90s Gen 5 журнал `BIOS Event Log` находится в разделе `Main`. Записей в нем не было. Нажал `Clear BIOS Event Log` и подтвердил очистку.

В журнале бывают записи о POST, изменениях настроек BIOS и обновлениях прошивки. Перед передачей ПК его можно очистить, чтобы видеть только новые события.

![Подтверждение очистки журнала](screenshots/lesson_11/08-clear-confirm.jpg)

![Пустой журнал после очистки](screenshots/lesson_11/08-event-log.jpg)

## 9. Заводские настройки

В разделе `Restart` выбрал `Load Factory Defaults` и подтвердил `Factory Defaults`. Так можно вернуть стандартные настройки BIOS. Файлы на диске при этом сохраняются.

В разделе `Security` нашел `Reset system to Factory Default`. Этот сброс затрагивает настройки и внутренние данные UEFI. Его можно использовать при подготовке компьютера к передаче или списанию. По инструкции Lenovo перед сбросом нужно деактивировать `Absolute Persistence` и снять пароль NVMe, если он установлен. Полный сброс не запускал.

![Загрузка заводских настроек BIOS](screenshots/lesson_11/09-load-defaults.jpg)

![Пункт полного сброса](screenshots/lesson_11/09-factory-reset-option.jpg)

## 10. Подготовка компьютера для сотрудника

Для этой проверки использовал ThinkCentre M90s Gen 5.

1. В разделе `Advanced` открыл `CPU Setup`. Виртуализация уже была включена.
2. В разделе `Security` открыл `TCG Feature Setup`. У `Security Chip 2.0` стояло `Enabled`.
3. В том же разделе открыл `Set Power-On Password`, ввел учебный пароль и сохранил форму. Статус остался `Not Installed`.
4. В разделе `Startup` выключил `Fast Boot`. `USB Boot Support` оставил включенным.
5. В разделе `Power` у `After Power Loss` выбрал `Power On`.
6. Нажал F10 и подтвердил сохранение. Снова открыл меню и проверил, что `Fast Boot` выключен, а `After Power Loss` остался в `Power On`. При отдельной проверке после F10 виртуализация и TPM тоже остались включены. В конце вернул `Last State` и включил `Fast Boot`.

После F10 симулятор остался в Setup, поэтому запроса пароля при включении не было. Пустые поля для снятия пароля симулятор не принял.

![Подтверждение сохранения через F10](screenshots/lesson_11/10-save.jpg)

![Power On после сохранения](screenshots/lesson_11/10-power-after-save.jpg)

![Fast Boot выключен после сохранения](screenshots/lesson_11/10-fast-boot-after-save.jpg)

![Виртуализация включена после сохранения](screenshots/lesson_11/10-virtualization-after-save.jpg)

![TPM включен после сохранения](screenshots/lesson_11/10-tpm-after-save.jpg)

## Состояние проверки

Симулятор подтвердил большинство параметров, но в задачах 6 и 10 запрос при включении и снятие пароля не удалось проверить. Эти пункты подтверждены частично.

---

[← Питание и охлаждение](https://github.com/Resolushh/Hardware-architecture/tree/lesson_10)　·　[Системы ввода-вывода →](https://github.com/Resolushh/Hardware-architecture/tree/lesson_12)
