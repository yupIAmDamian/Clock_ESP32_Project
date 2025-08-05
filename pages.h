#ifndef TIMER_H
#define TIMER_H
#include <pgmspace.h>
#include <Arduino.h>

static const char PAGE_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="sk">
  <head>
    <meta charset="utf-8" />
    <meta
      name="viewport"
      content="width=device-width, initial-scale=1.0, user-scalable=no"
    />
    <title>Časy budíkov</title>
    <style>
      .container {
        margin: 5% 10%;
        display: flex;
        align-items: center;
        width: 80%;
        flex-direction: column;
        font-family: Verdana, Geneva, Tahoma, sans-serif;
      }
      h1.title {
        color: rgb(7, 7, 120);
        text-align: center;
        font-size: 3rem;
        padding-bottom: 2rem;
      }
      #addTimer {
        width: 60px;
        height: 60px;
        background-color: rgb(178, 125, 228);
        color: white;
        border-radius: 50%;
        display: flex;
        align-items: center;
        justify-content: center;
        font-size: 2rem;
        cursor: pointer;
        margin-bottom: 20px;
      }

      #alarmClocks {
        width: 100%;
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 10px;
      }
      .alarm-item {
        display: flex;
        align-items: center;
        justify-content: space-between;
        padding: 1% 3%;
        width: 100%;
        border: 1px solid black;
        font-size: 1.5rem;
        font-weight: 500;
        border-radius: 1rem;
      }
      .alarm-checkbox {
        width: 30px;
        height: 30px;
        margin-right: 10px;
        cursor: pointer;
      }
    </style>
  </head>
  <body>
    <div class="container">
      <h1 class="title">Časy budíkov</h1>
      <div id="addTimer">&#43;</div>
      <div id="alarmClocks"></div>
    </div>

    <script>
      document.addEventListener("DOMContentLoaded", () => {
        const sendAlarm = async (url, timeValue, alarmName, checked, id) => {
          let response = await fetch(url, {
            method: "POST",
            body: JSON.stringify({
              id,
              timeValue,
              alarmName,
              checked,
            }),
            headers: { "Content-type": "application/json; charset=UTF-8" },
          });
          console.log(await response.json());
        };

        const getAlarms = async () => {
          let response = await fetch("/alarm/loadAlarms");
          let json = await response.json();
          return json;
        };

        const getAlarmInfo =  () => {
          const transformTime = (time) => {
            let timeArr = time.split(":");
            let intTime = parseInt(timeArr.join(""));

            return intTime;
          };
          const alarmName = prompt("Zadajte popis úlohy:") || "";

          date = new Date();

          let currentTime =
            `${String(date.getHours()).padStart(2, "0")}:${String(
              date.getMinutes()
            ).padStart(2, "0")}` || "00:00";

          let timeValue = prompt("Zadajte čas (HH:MM):", currentTime);
          if (!timeValue || !/^\d\d:\d\d$/.test(timeValue)) {
            alert("Neplatný formát času. Skús to ešte raz vo formáte HH:MM.");
          }
          
          return {
            timeValue: transformTime(timeValue),
            alarmName: alarmName
          };
        };

        const createStoredAlarms = async () => {
          let alarms = await getAlarms();
          alarms.forEach(({id, timeValue, alarmName, checked }) => {
            createAlarm(id, timeValue, alarmName, checked);
          });
        };
        createStoredAlarms();

        const createAlarm = (id, timeValue, alarmName, checked) => {
          const setLabelText = (timeValue, alarmName) => {
            let timeStr = String(timeValue);
            return `${alarmName} | ${timeStr.slice(0, 2)}:${timeStr.slice(2, 4)}`;
          };
          const li = document.createElement("li");
          li.classList.add("alarm-item");
          const checkbox = document.createElement("input");
          checkbox.type = "checkbox";
          checkbox.id = `chk-${timeValue}`;
          checkbox.className = "alarm-checkbox";
          checkbox.checked = checked;
          const label = document.createElement("span");
          label.textContent = setLabelText(timeValue, alarmName);
          label.setAttribute("for", checkbox.id);

          const removeButton = document.createElement("button");
          removeButton.textContent = "X";
          removeButton.className = "remove-button";
          removeButton.addEventListener("click", () => {
            li.remove();
            sendAlarm("alarm/delete", timeValue, alarmName, checked, id);
          });

          const updateButton = document.createElement("button");
          updateButton.textContent = "update";
          updateButton.className = "update-button";
          updateButton.addEventListener("click", () => {
            const { timeValue, alarmName } = getAlarmInfo();
            label.textContent = setLabelText(timeValue, alarmName);
            sendAlarm("alarm/update", timeValue, alarmName, checkbox.checked, id);
          });

          checkbox.addEventListener("change", () => {
            sendAlarm("alarm/check", timeValue, alarmName, checkbox.checked, id);
          });

          li.appendChild(checkbox);
          li.appendChild(label);
          li.appendChild(removeButton);
          li.appendChild(updateButton);
          alarmContainer.appendChild(li);
        };

        const addButton = document.getElementById("addTimer");
        const alarmContainer = document.getElementById("alarmClocks");

        addButton.addEventListener("click", () => {
          let id = Date.now() % 65536;
          const { timeValue, alarmName } = getAlarmInfo();
          if (timeValue) {
            createAlarm(id, timeValue, alarmName);
            sendAlarm("alarm/create", timeValue, alarmName, 0, id);
          }
        });
      });
    </script>
  </body>
</html>
)rawliteral";

#endif