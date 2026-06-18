#include <stdint.h>
#include <Arduino.h>

#ifndef GAME_H
#define GAME_H

const char GAME_HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en">
  <head>
    <meta charset="UTF-8" />
    <meta
      name="viewport"
      content="width=device-width, initial-scale=1, maximum-scale=1, viewport-fit=cover, user-scalable=no"
    />
    <title>Clockwise - Colarm Game</title>
    <link rel="preconnect" href="https://fonts.googleapis.com" />
    <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin />
    <link
      href="https://fonts.googleapis.com/css2?family=Pixelify+Sans:wght@400..700&family=Sixtyfour&display=swap"
      rel="stylesheet"
    />
    <style>
      :root {
        --bg-hi: #fb4a44;
        --bg-lo: #c20f1d;
        --yellow: #ffe24a;
        --yellow-soft: #ffd23f;
        --panel: #1c1130;
        --panel-edge: #3a2a5c;
        --good: #5be97a;
        --bad: #ff5570;
        --track: rgba(255, 255, 255, 0.22);
        --hub: #fff6e6;
      }

      * {
        box-sizing: border-box;
        -webkit-tap-highlight-color: transparent;
      }
      html,
      body {
        margin: 0;
        height: 100%;
      }
      body {
        background: radial-gradient(
          circle at 50% 0%,
          var(--bg-hi) 0%,
          var(--bg-lo) 78%
        );
        min-height: 100dvh;
        overflow: hidden;
        font-family: "Pixelify Sans", system-ui, sans-serif;
        color: var(--yellow);
        display: flex;
        justify-content: center;
        user-select: none;
        -webkit-user-select: none;
        touch-action: manipulation;
      }

      #app {
        position: relative;
        width: 100%;
        max-width: 480px;
        height: 100dvh;
        display: flex;
        flex-direction: column;
        padding-top: env(safe-area-inset-top);
      }

      /* HUD */
      #hud {
        position: relative;
        display: flex;
        align-items: center;
        justify-content: space-between;
        padding: 14px 18px 6px;
        flex: 0 0 auto;
        z-index: 5;
      }
      .hud-block {
        display: flex;
        flex-direction: column;
        align-items: flex-start;
        min-width: 64px;
      }
      .hud-block.right {
        align-items: flex-end;
      }
      .hud-label {
        font-size: 10px;
        letter-spacing: 0.18em;
        color: var(--yellow-soft);
        opacity: 0.65;
      }
      .hud-value {
        font-family: "Sixtyfour", monospace;
        font-size: clamp(16px, 5vw, 20px);
        line-height: 1.3;
        color: var(--yellow);
        transition: transform 0.18s ease;
      }
      .hud-value.pop {
        transform: scale(1.28);
      }

      #streakWrap {
        display: flex;
        align-items: center;
        gap: 4px;
        font-size: 12px;
        color: var(--yellow-soft);
        opacity: 0.55;
        transition:
          opacity 0.25s ease,
          transform 0.25s ease;
      }
      #streakWrap.lit {
        opacity: 1;
        transform: scale(1.08);
      }
      #streakStar {
        width: 16px;
        height: 16px;
        display: block;
      }
      #streakStar path {
        fill: var(--yellow-soft);
      }
      #streakWrap.lit #streakStar path {
        fill: var(--yellow);
      }

      #pauseBtn {
        position: absolute;
        top: 14px;
        right: 18px;
        width: 34px;
        height: 34px;
        border: 2px solid var(--yellow-soft);
        border-radius: 9px;
        background: rgba(0, 0, 0, 0.12);
        display: flex;
        align-items: center;
        justify-content: center;
        padding: 0;
        opacity: 0.85;
      }
      #pauseBtn .bars {
        display: flex;
        gap: 3px;
      }
      #pauseBtn .bars span {
        width: 3px;
        height: 12px;
        background: var(--yellow);
        border-radius: 1px;
      }
      #pauseBtn.is-paused .bars {
        display: none;
      }
      #pauseBtn .play {
        width: 0;
        height: 0;
        border-style: solid;
        border-width: 6px 0 6px 9px;
        border-color: transparent transparent transparent var(--yellow);
        display: none;
        margin-left: 1px;
      }
      #pauseBtn.is-paused .play {
        display: block;
      }
      #hud .hud-block.right {
        padding-right: 42px;
      }

      /* STAGE */
      #stage {
        flex: 1 1 auto;
        display: flex;
        flex-direction: column;
        align-items: center;
        justify-content: center;
        position: relative;
        min-height: 0;
        padding: 0 8% 4%;
      }

      .wheel-wrap {
        position: relative;
        width: min(78vw, 78dvh, 360px);
        aspect-ratio: 1/1;
        flex: 0 0 auto;
      }

      /* Dashed orbit ring */
      .track {
        position: absolute;
        inset: 0;
        border-radius: 50%;
        border: 2px dashed var(--track);
      }

      /* Ring rotates — dots are children of this */
      .ring {
        position: absolute;
        inset: 0;
        transform: rotate(0deg);
        will-change: transform;
      }

      .dot {
        position: absolute;
        border-radius: 50%;
        transform: translate(-50%, -50%);
        border: 3px solid var(--hub);
        box-shadow: 0 2px 6px rgba(0, 0, 0, 0.28);
      }
      .dot.active {
        outline: 3px solid var(--yellow);
        outline-offset: 2px;
      }

      .hub {
        position: absolute;
        left: 50%;
        top: 50%;
        width: 21%;
        height: 21%;
        transform: translate(-50%, -50%);
        background: radial-gradient(
          circle at 35% 32%,
          #fffef6 0%,
          var(--hub) 55%,
          #f3dfae 100%
        );
        border-radius: 50%;
        box-shadow:
          0 3px 10px rgba(0, 0, 0, 0.35),
          inset 0 0 0 2px rgba(255, 255, 255, 0.6);
        z-index: 4;
      }
      .hub::after {
        content: "";
        position: absolute;
        inset: -14%;
        border-radius: 50%;
        border: 2px solid transparent;
        transition: border-color 0.25s ease;
      }
      .hub.asking::after {
        border-color: var(--yellow);
        animation: hubPulse 1s ease-in-out infinite;
      }
      @keyframes hubPulse {
        0%,
        100% {
          transform: scale(1);
          opacity: 0.9;
        }
        50% {
          transform: scale(1.16);
          opacity: 0.25;
        }
      }

      .brand {
        margin-top: 14px;
        font-family: "Sixtyfour", monospace;
        font-size: clamp(11px, 3.4vw, 14px);
        letter-spacing: 0.12em;
        color: var(--yellow);
        opacity: 0.85;
        text-align: center;
      }
      .brand span {
        opacity: 0.55;
      }

      /* FEEDBACK */
      #feedback {
        position: absolute;
        left: 50%;
        top: 38%;
        transform: translate(-50%, -50%) scale(0.6);
        font-family: "Sixtyfour", monospace;
        font-size: clamp(20px, 7vw, 30px);
        opacity: 0;
        pointer-events: none;
        text-shadow: 0 3px 0 rgba(0, 0, 0, 0.25);
        z-index: 10;
        white-space: nowrap;
      }
      #feedback.show {
        animation: popFeedback 0.85s ease forwards;
      }
      #feedback.good {
        color: var(--good);
      }
      #feedback.bad {
        color: var(--bad);
      }
      @keyframes popFeedback {
        0% {
          opacity: 0;
          transform: translate(-50%, -50%) scale(0.5);
        }
        18% {
          opacity: 1;
          transform: translate(-50%, -50%) scale(1.15);
        }
        32% {
          transform: translate(-50%, -50%) scale(1);
        }
        78% {
          opacity: 1;
          transform: translate(-50%, -60%) scale(1);
        }
        100% {
          opacity: 0;
          transform: translate(-50%, -78%) scale(0.92);
        }
      }

      /* QUESTION SHEET */
      #question {
        position: absolute;
        left: 0;
        right: 0;
        bottom: 0;
        background: linear-gradient(180deg, var(--panel) 0%, #150b24 100%);
        border-top: 1px solid var(--panel-edge);
        border-radius: 22px 22px 0 0;
        padding: 20px 22px calc(22px + env(safe-area-inset-bottom));
        transform: translateY(112%);
        transition: transform 0.42s cubic-bezier(0.22, 0.9, 0.24, 1.1);
        box-shadow: 0 -10px 30px rgba(0, 0, 0, 0.35);
        z-index: 6;
      }
      #question.show {
        transform: translateY(0);
      }

      /* TIMER BAR */
      #timerWrap {
        width: 100%;
        height: 6px;
        background: rgba(255, 255, 255, 0.1);
        border-radius: 3px;
        overflow: hidden;
        margin-bottom: 16px;
      }
      #timerBar {
        width: 100%;
        height: 100%;
        background: var(--yellow);
        transform-origin: left center;
        will-change: transform;
      }

      .q-text {
        margin: 0 0 16px;
        text-align: center;
        font-size: clamp(14px, 4vw, 17px);
        line-height: 1.45;
        color: var(--yellow);
      }
      .q-actions {
        display: flex;
        gap: 14px;
        justify-content: center;
      }
      .ans-btn {
        flex: 1;
        max-width: 160px;
        min-height: 50px;
        border-radius: 999px;
        border: 2px solid var(--yellow);
        background: transparent;
        color: var(--yellow);
        font-family: "Pixelify Sans", sans-serif;
        font-weight: 700;
        font-size: 16px;
        letter-spacing: 0.04em;
        transition:
          transform 0.12s ease,
          background-color 0.2s ease,
          color 0.2s ease,
          opacity 0.2s ease;
      }
      .ans-btn:active {
        transform: scale(0.94);
      }
      .ans-btn.correct {
        background: var(--good);
        border-color: var(--good);
        color: #072b12;
      }
      .ans-btn.wrong {
        background: var(--bad);
        border-color: var(--bad);
        color: #330610;
      }
      .ans-btn.dim {
        opacity: 0.35;
      }
      .ans-btn:disabled {
        pointer-events: none;
      }

      /* OVERLAYS */
      .overlay {
        position: absolute;
        inset: 0;
        background: rgba(15, 4, 10, 0.72);
        backdrop-filter: blur(2px);
        display: flex;
        flex-direction: column;
        align-items: center;
        justify-content: center;
        gap: 18px;
        text-align: center;
        padding: 0 12%;
        z-index: 20;
        opacity: 1;
        transition:
          opacity 0.3s ease,
          visibility 0.3s ease;
      }
      .overlay.hidden {
        opacity: 0;
        visibility: hidden;
        pointer-events: none;
      }
      .overlay h1 {
        font-family: "Sixtyfour", monospace;
        font-size: clamp(30px, 11vw, 46px);
        margin: 0;
        color: var(--yellow);
        letter-spacing: 0.03em;
        text-shadow: 0 4px 0 rgba(0, 0, 0, 0.3);
      }
      .overlay h2 {
        font-family: "Sixtyfour", monospace;
        font-size: clamp(22px, 8vw, 32px);
        margin: 0;
        color: var(--yellow);
      }
      .overlay p {
        margin: 0;
        font-size: clamp(13px, 3.8vw, 15px);
        line-height: 1.5;
        color: #fff3cf;
        opacity: 0.85;
        max-width: 300px;
      }
      .big-btn {
        margin-top: 6px;
        padding: 14px 30px;
        border-radius: 999px;
        border: 2px solid var(--yellow);
        background: var(--yellow);
        color: #3a0a10;
        font-family: "Pixelify Sans", sans-serif;
        font-weight: 700;
        font-size: 15px;
        letter-spacing: 0.06em;
        transition: transform 0.12s ease;
      }
      .big-btn:active {
        transform: scale(0.95);
      }

      /* WIN STATS */
      .win-stats {
        display: flex;
        gap: 24px;
        justify-content: center;
        width: 100%;
        margin: 4px 0;
      }
      .win-stat {
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 4px;
      }
      .win-stat-label {
        font-size: 10px;
        letter-spacing: 0.18em;
        color: var(--yellow-soft);
        opacity: 0.65;
      }
      .win-stat-value {
        font-family: "Sixtyfour", monospace;
        font-size: clamp(22px, 8vw, 32px);
        color: var(--yellow);
        text-shadow: 0 3px 0 rgba(0, 0, 0, 0.3);
      }
      .win-sub {
        font-size: clamp(12px, 3.5vw, 14px);
        color: #fff3cf;
        opacity: 0.75;
      }

      @media (prefers-reduced-motion: reduce) {
        .hub.asking::after {
          animation: none;
        }
        #feedback.show {
          animation: none;
          opacity: 1;
        }
      }
    </style>
  </head>
  <body>
    <div id="app">
      <header id="hud">
        <div class="hud-block">
          <span class="hud-label">SCORE</span>
          <span class="hud-value" id="scoreVal">0</span>
        </div>
        <div id="streakWrap">
          <svg id="streakStar" viewBox="0 0 24 24">
            <path
              d="M12 1l3.2 7.2L23 9l-6 5.4L18.5 23 12 18.6 5.5 23 7 14.4 1 9l7.8-.8z"
            />
          </svg>
          <span id="streakVal">0</span>
        </div>
        <div class="hud-block right">
          <span class="hud-label">GOAL</span>
          <span class="hud-value">100</span>
        </div>
        <button id="pauseBtn" aria-label="Pause">
          <div class="bars"><span></span><span></span></div>
          <div class="play"></div>
        </button>
      </header>

      <main id="stage">
        <div class="wheel-wrap" id="wheelWrap">
          <div class="track"></div>
          <div class="ring" id="ring"></div>
          <div class="hub" id="hub"></div>
        </div>
        <div class="brand">CLOCKWISE <br/> COLARM</span></div>
      </main>

      <div id="feedback"></div>

      <section id="question">
        <div id="timerWrap">
          <div id="timerBar"></div>
        </div>
        <p class="q-text" id="qText">Is the colour different than before?</p>
        <div class="q-actions">
          <button class="ans-btn" id="btnNo">No</button>
          <button class="ans-btn" id="btnYes">Yes</button>
        </div>
      </section>

      <div class="overlay" id="startOverlay">
        <h1>CLOCK<br />WISE</h1>
        <p>
          Watch the highlighted circle. When the wheel stops, answer carefully whether the colour has changed or stayed the same! Reach 100 points to stop your alarm
        </p>
        <button class="big-btn" id="startBtn">TAP TO START</button>
      </div>

      <div class="overlay hidden" id="pauseOverlay">
        <h2>PAUSED</h2>
        <button class="big-btn" id="resumeBtn">RESUME</button>
      </div>

      <div class="overlay hidden" id="winOverlay">
        <h2>YOU WIN!</h2>
        <div class="win-stats">
          <div class="win-stat">
            <span class="win-stat-label">SCORE</span>
            <span class="win-stat-value" id="winScore">0</span>
          </div>
          <div class="win-stat">
            <span class="win-stat-label">BEST STREAK</span>
            <span class="win-stat-value" id="winStreak">0</span>
          </div>
        </div>
        <p class="win-sub" id="winAccuracy"></p>
        <button class="big-btn" id="playAgainBtn">PLAY AGAIN</button>
      </div>
    </div>
    <script>
      (function () {
        "use strict";

        /*----CONFIG----*/
        var N = 10;
        var ORBIT_R_PCT = 35;
        var DOT_SIZE_PCT = 15
        var WIN_SCORE = 100;
        var TIMER_MAX = 2.0; 

        var IDLE_SPIN_SPEED = 16;
        var MOVE_BASE_MS = 670;
        var MOVE_PER_STEP_MS = 130;
        var IDLE_MIN_MS = 550;
        var IDLE_MAX_MS = 1050;
        var FEEDBACK_MS = 900;

        var COLOR_A = "#ff2e9b";
        var COLOR_B = "#5b5bf7";

        var reducedMotion = !!(
          window.matchMedia &&
          window.matchMedia("(prefers-reduced-motion:reduce)").matches
        );

        /*----STATE----*/
        var S = {
          INTRO: "intro",
          IDLE: "idle",
          MOVING: "moving",
          ASKING: "asking",
          FEEDBACK: "feedback",
          PAUSED: "paused",
          WIN: "win",
        };
        var state = S.INTRO;
        var prevState = S.IDLE;

        var dots = [];
        var activeIdx = 0; // dot index currently active
        var targetIdx = 0; // target dot that will be active after move
        var prevColor = null; // color of dot active on the PREVIOUS spin
        var isFirstSpin = true;

        var score = 0;
        var streak = 0;
        var bestStreak = 0;
        var totalQ = 0;
        var correctQ = 0;

        var ringAngle = 0;
        var ringMode = "hold"; // 'spin' | 'tween' | 'hold'
        var tweenStart = 0,
          tweenFrom = 0,
          tweenTo = 0,
          tweenDur = 0;
        
        var timerRemaining = 0;
        var rafId = null;
        var lastTs = null;

        /*-----DOM-----*/
        var ringEl = document.getElementById("ring");
        var hubEl = document.getElementById("hub");
        var wheelWrapEl = document.getElementById("wheelWrap");
        var scoreEl = document.getElementById("scoreVal");
        var streakWrap = document.getElementById("streakWrap");
        var streakValEl = document.getElementById("streakVal");
        var questionEl = document.getElementById("question");
        var qTextEl = document.getElementById("qText");
        var timerBarEl = document.getElementById("timerBar");
        var btnYes = document.getElementById("btnYes");
        var btnNo = document.getElementById("btnNo");
        var feedbackEl = document.getElementById("feedback");
        var startOverlay = document.getElementById("startOverlay");
        var pauseOverlay = document.getElementById("pauseOverlay");
        var winOverlay = document.getElementById("winOverlay");

        /*-----HELPERS-----*/
        function rand(a, b) {
          return Math.random() * (b - a) + a;
        }
        function randInt(a, b) {
          return Math.floor(rand(a, b + 1));
        }
        function easeOutCubic(t) {
          return 1 - Math.pow(1 - t, 3);
        }

        /*-----BUILD DOTS-----*/
        function buildDots() {
          ringEl.innerHTML = "";
          dots = [];

          var colors = [];
          var primary = Math.random() < 0.5 ? COLOR_A : COLOR_B;
          var secondary = primary === COLOR_A ? COLOR_B : COLOR_A;
          
          for (var i = 0; i < 7; i++) colors.push(primary);
          for (var i = 0; i < 3; i++) colors.push(secondary);

          for (var i = colors.length - 1; i > 0; i--) {
            var j = Math.floor(Math.random() * (i + 1));
            var temp = colors[i];
            colors[i] = colors[j];
            colors[j] = temp;
          }

          var W = wheelWrapEl.offsetWidth;
          var dotPx = (DOT_SIZE_PCT / 100) * W;

          for (var j = 0; j < N; j++) {
            var angDeg = j * (360 / N);
            var angRad = (angDeg * Math.PI) / 180;

            var cx_pct = 50 + ORBIT_R_PCT * Math.sin(angRad); 
            var cy_pct = 50 - ORBIT_R_PCT * Math.cos(angRad);

            var el = document.createElement("div");
            el.className = "dot";
            el.style.width = dotPx + "px";
            el.style.height = dotPx + "px";
            el.style.left = cx_pct + "%";
            el.style.top = cy_pct + "%";
            el.style.background = colors[j];

            ringEl.appendChild(el); 
            dots.push({ color: colors[j], el: el });
          }
        }

        function setActive(idx) {
          for (var i = 0; i < dots.length; i++)
            dots[i].el.classList.toggle("active", i === idx);
        }

        function applyRing() {
          ringEl.style.transform = "rotate(" + ringAngle + "deg)";
        }

        /*-----ANIMATION LOOP-----*/
        function tick(ts) {
          if (lastTs === null) lastTs = ts;
          var dt = (ts - lastTs) / 1000;
          lastTs = ts;

          if (ringMode === "spin") {
            ringAngle += IDLE_SPIN_SPEED * dt;
            applyRing();
          } else if (ringMode === "tween") {
            var t = tweenDur > 0 ? (ts - tweenStart) / tweenDur : 1;
            if (t >= 1) {
              ringAngle = tweenTo;
              ringMode = "hold";
              applyRing();
              onMoveComplete();
            } else {
              ringAngle = tweenFrom + (tweenTo - tweenFrom) * easeOutCubic(t);
              applyRing();
            }
          }

          /* Timer Logic */
          if (state === S.ASKING) {
            timerRemaining -= dt;
            var pct = Math.max(0, timerRemaining / TIMER_MAX);
            timerBarEl.style.transform = "scaleX(" + pct + ")";
            
            if (timerRemaining <= 0) {
              answerTimeout();
            }
          }

          if (state !== S.PAUSED) rafId = requestAnimationFrame(tick);
          else rafId = null;
        }

        function ensureLoop() {
          if (rafId === null && state !== S.PAUSED) {
            lastTs = null;
            rafId = requestAnimationFrame(tick);
          }
        }

        /*-----GAME FLOW-----*/
        function startGame() {
          startOverlay.classList.add("hidden");
          winOverlay.classList.add("hidden");

          score = 0;
          streak = 0;
          bestStreak = 0;
          totalQ = 0;
          correctQ = 0;
          scoreEl.textContent = "0";
          streakValEl.textContent = "0";
          streakWrap.classList.remove("lit");

          activeIdx = 0;
          ringAngle = 0;
          isFirstSpin = true;
          prevColor = null;

          buildDots();
          applyRing();
          setActive(activeIdx);

          state = S.IDLE;
          goIdle();
          ensureLoop();
        }

        function goIdle() {
          state = S.IDLE;
          ringMode = reducedMotion ? "hold" : "spin";
          hubEl.classList.remove("asking");
          var wait = reducedMotion ? 250 : randInt(IDLE_MIN_MS, IDLE_MAX_MS);
          setTimeout(function () {
            if (state === S.IDLE) beginMove();
          }, wait);
        }

        function beginMove() {
          var step = randInt(1, 3);
          targetIdx = (activeIdx - step + N) % N;

          var delta = step * (360 / N);
          var flourish = !reducedMotion && Math.random() < 0.18 ? 360 : 0;

          tweenFrom = ringAngle;
          tweenTo = ringAngle + delta + flourish;
          tweenDur =
            (reducedMotion ? 300 : MOVE_BASE_MS + step * MOVE_PER_STEP_MS) +
            flourish * 0.6;

          state = S.MOVING;
          ringMode = "tween";
          tweenStart = performance.now();

          targetIdx = (activeIdx - step + N) % N;

          ensureLoop();
        }

        function onMoveComplete() {
          if (state !== S.MOVING) return;

          var nowColor = dots[targetIdx].color;
          setActive(targetIdx);

          if (isFirstSpin) {
            activeIdx = targetIdx;
            prevColor = nowColor;
            isFirstSpin = false;
            state = S.IDLE;
            goIdle();
            return;
          }

          var colorChanged = nowColor !== prevColor;
          
          var askIfSame = Math.random() < 0.5;
          qTextEl.textContent = askIfSame 
            ? "Is the colour the same as before?" 
            : "Is the colour different from before?";

          var expectedYes = askIfSame ? !colorChanged : colorChanged;

          onMoveComplete._correctAnswer = expectedYes;
          onMoveComplete._nowColor = nowColor;

          timerRemaining = TIMER_MAX;
          timerBarEl.style.transform = "scaleX(1)";

          state = S.ASKING;
          hubEl.classList.add("asking");
          questionEl.classList.add("show");
          btnYes.disabled = false;
          btnNo.disabled = false;
          btnYes.className = "ans-btn";
          btnNo.className = "ans-btn";
        }

        function answer(saidYes) {
          if (state !== S.ASKING) return;
          state = S.FEEDBACK;
          hubEl.classList.remove("asking");

          var correct = saidYes === onMoveComplete._correctAnswer;
          var pressed = saidYes ? btnYes : btnNo;
          var other = saidYes ? btnNo : btnYes;
          pressed.classList.add(correct ? "correct" : "wrong");
          other.classList.add("dim");
          btnYes.disabled = true;
          btnNo.disabled = true;

          totalQ++;
          if (correct) {
            score += 5;
            streak++;
            correctQ++;
          } else {
            score -= 5;
            streak = 0;
          }
          if (streak > bestStreak) bestStreak = streak;

          scoreEl.textContent = score;
          bump(scoreEl);
          streakValEl.textContent = streak;
          streakWrap.classList.toggle("lit", streak >= 2);
          showFeedback(correct, correct ? "+5" : "-5");

          setTimeout(function () {
            questionEl.classList.remove("show");
            setTimeout(function () {
              if (state !== S.FEEDBACK) return;
              activeIdx = targetIdx;
              prevColor = dots[activeIdx].color;
              setActive(activeIdx);

              if (score >= WIN_SCORE) {
                triggerWin();
                return;
              }
              goIdle();
            }, 220);
          }, FEEDBACK_MS);
        }

        function answerTimeout() {
          if (state !== S.ASKING) return;
          state = S.FEEDBACK;
          hubEl.classList.remove("asking");

          btnYes.disabled = true;
          btnNo.disabled = true;

          totalQ++;
          score -= 5;
          streak = 0;

          scoreEl.textContent = score;
          bump(scoreEl);
          streakValEl.textContent = streak;
          streakWrap.classList.remove("lit");
          showFeedback(false, "TIME!");

          setTimeout(function () {
            questionEl.classList.remove("show");
            setTimeout(function () {
              if (state !== S.FEEDBACK) return;
              activeIdx = targetIdx;
              prevColor = dots[activeIdx].color;
              setActive(activeIdx);

              if (score >= WIN_SCORE) {
                triggerWin();
                return;
              }
              goIdle();
            }, 220);
          }, FEEDBACK_MS);
        }

        function triggerWin() {
          state = S.WIN;
          if (rafId !== null) {
            cancelAnimationFrame(rafId);
            rafId = null;
          }
          fetch('/stop_alarm').then(response => console.log("Alarm stopped!"));
          document.getElementById("winScore").textContent = score;
          document.getElementById("winStreak").textContent = bestStreak;
          var pct = totalQ > 0 ? Math.round((correctQ / totalQ) * 100) : 0;
          document.getElementById("winAccuracy").textContent =
            correctQ + " of " + totalQ + " correct (" + pct + "% accuracy)";
          winOverlay.classList.remove("hidden");
        }

        function bump(el) {
          el.classList.remove("pop");
          void el.offsetWidth;
          el.classList.add("pop");
        }

        function showFeedback(correct, text) {
          feedbackEl.textContent = text;
          feedbackEl.className = "feedback " + (correct ? "good" : "bad");
          void feedbackEl.offsetWidth;
          feedbackEl.classList.add("show");
        }

        /* ── PAUSE ── */
        function pauseGame() {
          if (state === S.PAUSED || state === S.INTRO || state === S.WIN)
            return;
          prevState = state;
          state = S.PAUSED;
          document.getElementById("pauseBtn").classList.add("is-paused");
          pauseOverlay.classList.remove("hidden");
        }
        function resumeGame() {
          if (state !== S.PAUSED) return;
          state = prevState;
          document.getElementById("pauseBtn").classList.remove("is-paused");
          pauseOverlay.classList.add("hidden");
          if (ringMode === "tween") {
            var progress = (ringAngle - tweenFrom) / (tweenTo - tweenFrom) || 0;
            tweenStart = performance.now() - tweenDur * progress;
          }
          ensureLoop();
        }

        /* ── EVENTS ── */
        document
          .getElementById("startBtn")
          .addEventListener("click", startGame);
        document
          .getElementById("playAgainBtn")
          .addEventListener("click", startGame);
        document
          .getElementById("resumeBtn")
          .addEventListener("click", resumeGame);
        document
          .getElementById("pauseBtn")
          .addEventListener("click", function () {
            if (state === S.PAUSED) resumeGame();
            else pauseGame();
          });
        btnYes.addEventListener("click", function () {
          answer(true);
        });
        btnNo.addEventListener("click", function () {
          answer(false);
        });
        document.addEventListener("visibilitychange", function () {
          if (document.hidden && state !== S.PAUSED) {
            pauseGame();
          }
        });
      })();
    </script>
  </body>
</html>
)rawliteral";

#endif