#pragma once

const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE HTML>
<html lang="en">

<!-- Rui Santos - Complete project details at https://RandomNerdTutorials.com

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files.
The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software. -->

<head>
    <meta charset='utf-8'>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Growatt Inverter</title>
    <script src="https://cdnjs.cloudflare.com/ajax/libs/Chart.js/4.2.1/chart.umd.min.js" integrity="sha512-GCiwmzA0bNGVsp1otzTJ4LWQT2jjGJENLGyLlerlzckNI30moi2EQT0AfRI7fLYYYDKR+7hnuh35r3y1uJzugw==" crossorigin="anonymous" referrerpolicy="no-referrer"></script>

    <style>
        body {
            min-width: 310px;
            max-width: 800px;
            height: 400px;
            margin: 0 auto;
            font-family: Arial;
        }

        h2 {
            font-size: 2.5rem;
            text-align: center;
        }

        div {
            font-size: 1rem;
            padding: 10px 0px 10px 0px;
        }

        .linkButtonBar {
            text-align: center;
            padding: 20px 0px 20px 0px;
        }

        .linkButton {
            -webkit-border-radius: 4px;
            -moz-border-radius: 4px;
            border-radius: 4px;
            border: solid 1px #91ca5f;
            text-shadow: 0 -1px 0 rgba(0, 0, 0, 0.4);
            -webkit-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            -moz-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            background: #6eb92b;
            color: #FFF;
            padding: 8px 12px;
            text-decoration: none;
            display: inline-block;
            margin: 2px;
            font-size: .8rem;
            text-align: center;
        }

        .yellow {
            border: solid 1px rgb(202, 189, 95);
            text-shadow: 0 -1px 0 rgba(0, 0, 0, 0.4);
            -webkit-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            -moz-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            background:rgb(185, 178, 43);
        }

        .red {
            border: solid 1px rgb(202, 95, 95);
            text-shadow: 0 -1px 0 rgba(0, 0, 0, 0.4);
            -webkit-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            -moz-box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            box-shadow: inset 0 1px 0 rgba(255, 255, 255, 0.4), 0 1px 1px rgba(0, 0, 0, 0.2);
            background:rgb(185, 43, 43);
        }
    </style>
    <style>
        :root {
            color-scheme: light dark;
            --page: #f3f6f8;
            --surface: #ffffff;
            --text: #172b3a;
            --muted: #647782;
            --line: #e3eaed;
            --accent: #087e78;
            --accent-dark: #06645f;
            --accent-soft: #e4f4f1;
            --warning: #946200;
            --warning-soft: #fff4d6;
            --danger: #a43535;
            --danger-soft: #fff0ef;
            --action-surface: rgba(255, 255, 255, 0.74);
            --action-link-color: #4b626e;
            --action-hover-border: #c9e6e2;
            --empty-border: #cbd8dc;
            --chart-text: #526873;
            --chart-grid: #edf1f2;
            --shadow: 0 12px 32px rgba(24, 49, 62, 0.06);
        }

        @media (prefers-color-scheme: dark) {
            :root {
                color-scheme: dark;
                --page: #10191f;
                --surface: #18252d;
                --text: #e5edf0;
                --muted: #a0b1b8;
                --line: #2c3c45;
                --accent: #45b8ad;
                --accent-dark: #91ded5;
                --accent-soft: #203d3b;
                --warning: #f0c66f;
                --warning-soft: #3c321b;
                --danger: #ff9b94;
                --danger-soft: #3a2526;
                --action-surface: rgba(24, 37, 45, 0.88);
                --action-link-color: #c1cfd4;
                --action-hover-border: #37645f;
                --empty-border: #52636b;
                --chart-text: #b7c5ca;
                --chart-grid: #2c3c45;
                --shadow: 0 12px 32px rgba(0, 0, 0, 0.24);
            }
        }

        * {
            box-sizing: border-box;
        }

        body {
            min-width: 320px;
            min-height: 100vh;
            max-width: none;
            height: auto;
            margin: 0;
            background: var(--page);
            color: var(--text);
            font-family: Inter, ui-sans-serif, system-ui, -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif;
            -webkit-font-smoothing: antialiased;
        }

        a {
            color: inherit;
        }

        .dashboard {
            width: min(1120px, 100%);
            margin: 0 auto;
            padding: 36px 28px 32px;
        }

        .dashboard div {
            padding: 0;
            font-size: inherit;
        }

        .topbar,
        .brand,
        .section-heading,
        .panel-heading,
        .metric-reading {
            display: flex;
            align-items: center;
        }

        .topbar,
        .section-heading,
        .panel-heading {
            justify-content: space-between;
        }

        .topbar {
            gap: 20px;
            margin-bottom: 30px;
        }

        .brand {
            gap: 14px;
        }

        .brand-mark {
            display: grid;
            width: 48px;
            height: 48px;
            place-items: center;
            border-radius: 15px;
            background: var(--accent);
            color: #fff;
            font-size: 15px;
            font-weight: 800;
            letter-spacing: -0.06em;
            box-shadow: 0 7px 16px rgba(8, 126, 120, 0.2);
        }

        .eyebrow {
            margin: 0 0 4px;
            color: var(--muted);
            font-size: 11px;
            font-weight: 750;
            letter-spacing: 0.12em;
            text-transform: uppercase;
        }

        h1,
        h2,
        h3,
        p {
            margin-top: 0;
        }

        h1 {
            margin-bottom: 0;
            font-size: clamp(22px, 3vw, 29px);
            letter-spacing: -0.04em;
            line-height: 1.15;
        }

        h2 {
            margin-bottom: 4px;
            font-size: 19px;
            letter-spacing: -0.025em;
            text-align: left;
        }

        .device-status {
            display: inline-flex;
            align-items: center;
            gap: 9px;
            padding: 9px 13px;
            border: 1px solid var(--line);
            border-radius: 999px;
            background: var(--surface);
            color: var(--muted);
            font-size: 13px;
            font-weight: 650;
            white-space: nowrap;
        }

        .status-dot {
            width: 8px;
            height: 8px;
            border-radius: 50%;
            background: #c18a21;
            box-shadow: 0 0 0 3px rgba(193, 138, 33, 0.12);
        }

        .device-status[data-state="online"] .status-dot {
            background: #15936d;
            box-shadow: 0 0 0 3px rgba(21, 147, 109, 0.12);
        }

        .device-status[data-state="offline"] .status-dot {
            background: #c14c45;
            box-shadow: 0 0 0 3px rgba(193, 76, 69, 0.12);
        }

        .action-bar {
            display: flex;
            flex-wrap: wrap;
            gap: 8px;
            margin: 12px 0 34px;
            padding: 10px;
            border: 1px solid var(--line);
            border-radius: 16px;
            background: var(--action-surface);
        }

        .action-link {
            display: inline-flex;
            min-height: 38px;
            align-items: center;
            justify-content: center;
            padding: 0 13px;
            border: 1px solid transparent;
            border-radius: 10px;
            color: var(--action-link-color);
            font-size: 13px;
            font-weight: 650;
            text-decoration: none;
            transition: background 140ms ease, color 140ms ease, border-color 140ms ease;
        }

        .action-link:hover,
        .action-link:focus-visible {
            border-color: var(--action-hover-border);
            background: var(--accent-soft);
            color: var(--accent-dark);
            outline: none;
        }

        .action-link.warning {
            margin-left: auto;
            background: var(--warning-soft);
            color: var(--warning);
        }

        .action-link.danger {
            background: var(--danger-soft);
            color: var(--danger);
        }

        main {
            display: grid;
            gap: 12px;
        }

        .section-heading {
            gap: 16px;
            margin: 0 2px 2px;
        }

        .section-subtitle,
        .last-updated {
            margin-bottom: 0;
            color: var(--muted);
            font-size: 13px;
            line-height: 1.5;
        }

        .last-updated {
            text-align: right;
        }

        .panel {
            min-width: 0;
            padding: 22px 24px;
            border: 1px solid var(--line);
            border-radius: 18px;
            background: var(--surface);
            box-shadow: var(--shadow);
        }

        .panel-heading {
            gap: 16px;
            margin-bottom: 14px;
        }

        .panel-title {
            margin-bottom: 4px;
            font-size: 15px;
            font-weight: 720;
        }

        .panel-description,
        .refresh-note {
            margin-bottom: 0;
            color: var(--muted);
            font-size: 12px;
        }

        .refresh-note {
            white-space: nowrap;
        }

        .chart-wrap {
            position: relative;
            height: clamp(230px, 34vw, 340px);
        }

        .metric-grid {
            display: grid;
            gap: 12px;
        }

        .metric-group {
            min-width: 0;
            padding: 15px 18px;
            border: 1px solid var(--line);
            border-radius: 15px;
            background: var(--surface);
            box-shadow: 0 6px 18px rgba(24, 49, 62, 0.035);
        }

        .metric-group-title {
            margin: 0 0 6px;
            color: var(--muted);
            font-size: 13px;
            font-weight: 700;
        }

        .metric-group-readings {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(min(100%, 240px), 1fr));
            column-gap: 18px;
        }

        .metric-card {
            min-width: 0;
            display: flex;
            align-items: baseline;
            justify-content: space-between;
            gap: 10px;
            padding: 7px 0;
            border-top: 1px solid var(--line);
        }

        .metric-name {
            min-width: 0;
            color: var(--muted);
            font-size: 12px;
            font-weight: 650;
            text-decoration: none;
            overflow-wrap: anywhere;
        }

        .metric-name:hover {
            color: var(--accent);
        }

        .metric-reading {
            display: flex;
            align-items: baseline;
            gap: 7px;
            flex-shrink: 0;
        }

        .metric-value {
            overflow: hidden;
            font-size: clamp(16px, 1.8vw, 20px);
            font-variant-numeric: tabular-nums;
            font-weight: 750;
            letter-spacing: -0.04em;
            text-overflow: ellipsis;
            white-space: nowrap;
        }

        .metric-unit {
            color: var(--muted);
            font-size: 12px;
            font-weight: 600;
            white-space: nowrap;
        }

        .empty-state {
            grid-column: 1 / -1;
            padding: 28px 20px;
            border: 1px dashed var(--empty-border);
            border-radius: 15px;
            color: var(--muted);
            text-align: center;
        }

        @media (max-width: 640px) {
            .dashboard {
                padding: 22px 15px 26px;
            }

            .topbar {
                align-items: flex-start;
                margin-bottom: 22px;
            }

            .brand {
                gap: 10px;
            }

            .brand-mark {
                width: 42px;
                height: 42px;
                border-radius: 13px;
            }

            .device-status {
                padding: 8px 10px;
                font-size: 12px;
            }

            .action-bar {
                gap: 5px;
                margin-bottom: 25px;
                padding: 7px;
            }

            .action-link {
                min-height: 36px;
                padding: 0 9px;
                font-size: 12px;
            }

            .action-link.warning {
                margin-left: 0;
            }

            .section-heading {
                align-items: flex-start;
            }

            .last-updated {
                max-width: 45%;
                font-size: 11px;
            }

            .panel {
                padding: 17px 15px;
                border-radius: 15px;
            }

            .chart-wrap {
                height: 245px;
            }
        }

        @media (prefers-reduced-motion: reduce) {
            *,
            *::before,
            *::after {
                scroll-behavior: auto !important;
                transition-duration: 0.01ms !important;
            }
        }
    </style>
</head>

<body>
    <div class="dashboard">
        <header class="topbar">
            <div class="brand">
                <div class="brand-mark" aria-hidden="true">GW</div>
                <div>
                    <p class="eyebrow">Energy monitor</p>
                    <h1>Growatt Inverter</h1>
                </div>
            </div>
            <div class="device-status" id="connectionState" data-state="loading" role="status" aria-live="polite">
                <span class="status-dot" aria-hidden="true"></span>
                <span id="connectionLabel">Connecting</span>
            </div>
        </header>

        <main>
            <section class="section-heading" aria-labelledby="overviewTitle">
                <div>
                    <h2 id="overviewTitle">Live overview</h2>
                    <p class="section-subtitle">Inverter readings and recent output history</p>
                </div>
                <p class="last-updated" id="lastUpdated">Waiting for device data</p>
            </section>

            <section class="metric-grid" id="DataContainer" aria-label="Inverter readings" aria-live="polite">
                <div class="empty-state" id="emptyState">Waiting for the first reading…</div>
            </section>

            <section class="panel" aria-labelledby="chartTitle">
                <div class="panel-heading">
                    <div>
                        <h3 class="panel-title" id="chartTitle">Power History</h3>
                        <p class="panel-description">Live measurements from the last 30 minutes</p>
                    </div>
                    <p class="refresh-note">Refreshes every 5 seconds</p>
                </div>
                <div class="chart-wrap">
                    <canvas id="powerChart" aria-label="Inverter measurement history" role="img"></canvas>
                </div>
            </section>
        </main>

        <nav class="action-bar" aria-label="Device actions">
            <a href="./metrics" class="action-link">Metrics</a>
            <a href="./debug" class="action-link">Logs</a>
            <a onClick="return confirm('Starting config AP will disconnect you from the device. Are you sure?');" href="./startAp" class="action-link warning">Start Config AP</a>
            <a onClick="return confirm('This will reboot the WiFi stick. Are you sure?');" href="./reboot" class="action-link warning">Reboot</a>
            <a href="./postCommunicationModbus" class="action-link danger">RW Modbus</a>
        </nav>
    </div>

<script>
    const chartColors = ['#d95d78', '#e2933c', '#15937d', '#5678c8', '#8a66bb', '#c5a13a', '#647782'];
    const chartData = { labels: [], datasets: [] };
    const chartTimestamps = [];
    const metricElements = new Map();
    const chartDatasets = new Map();
    const historyDurationMs = 30 * 60 * 1000;
    const dataContainer = document.getElementById('DataContainer');
    const metricGroups = new Map();
    const getThemeColor = name =>
        getComputedStyle(document.documentElement).getPropertyValue(name).trim();
    const metricGroupDefinitions = [
        ['power', 'Power'],
        ['energy', 'Energy'],
        ['string1', 'String 1'],
        ['string2', 'String 2'],
        ['temperature', 'Temperature'],
        ['grid', 'Grid'],
        ['other', 'Other Readings']
    ];
    let chart = null;

    for (const [key, title] of metricGroupDefinitions) {
        const group = document.createElement('section');
        group.className = 'metric-group';
        group.hidden = true;

        const heading = document.createElement('h3');
        heading.className = 'metric-group-title';
        heading.textContent = title;

        const readings = document.createElement('div');
        readings.className = 'metric-group-readings';
        group.append(heading, readings);
        dataContainer.appendChild(group);
        metricGroups.set(key, { group, readings });
    }

    if (typeof Chart !== 'undefined') {
        chart = new Chart(document.getElementById('powerChart'), {
            type: 'line',
            data: chartData,
            options: {
                responsive: true,
                maintainAspectRatio: false,
                events: [],
                plugins: {
                    legend: {
                        position: 'top',
                        align: 'start',
                        labels: {
                            usePointStyle: true,
                            pointStyle: 'circle',
                            boxWidth: 7,
                            boxHeight: 7,
                            color: getThemeColor('--chart-text'),
                            padding: 18,
                            font: { family: 'system-ui', size: 12 }
                        }
                    },
                    tooltip: { enabled: false }
                },
                scales: {
                    x: {
                        grid: { display: false },
                        ticks: {
                            color: getThemeColor('--chart-text'),
                            maxTicksLimit: 7,
                            minRotation: 0,
                            maxRotation: 0
                        },
                        border: { display: false }
                    },
                    y: {
                        beginAtZero: true,
                        grid: { color: getThemeColor('--chart-grid') },
                        ticks: { color: getThemeColor('--chart-text') },
                        border: { display: false }
                    }
                }
            }
        });
    } else {
        console.warn('Chart.js is unavailable; showing readings without the chart.');
    }

    function updateChartTheme() {
        if (!chart) return;

        const textColor = getThemeColor('--chart-text');
        chart.options.plugins.legend.labels.color = textColor;
        chart.options.scales.x.ticks.color = textColor;
        chart.options.scales.y.ticks.color = textColor;
        chart.options.scales.y.grid.color = getThemeColor('--chart-grid');
        chart.update('none');
    }

    const colorSchemeQuery = window.matchMedia('(prefers-color-scheme: dark)');
    if (colorSchemeQuery.addEventListener) {
        colorSchemeQuery.addEventListener('change', updateChartTheme);
    } else {
        colorSchemeQuery.addListener(updateChartTheme);
    }

    function updateTimeAxisRotation() {
        if (!chart) return;

        const rotation = window.matchMedia('(max-width: 640px)').matches ? 90 : 0;
        const ticks = chart.options.scales.x.ticks;
        if (ticks.minRotation === rotation && ticks.maxRotation === rotation) return;

        ticks.minRotation = rotation;
        ticks.maxRotation = rotation;
        chart.update('none');
    }

    updateTimeAxisRotation();
    window.addEventListener('resize', updateTimeAxisRotation);

    function setConnectionState(state, label) {
        document.getElementById('connectionState').dataset.state = state;
        document.getElementById('connectionLabel').textContent = label;
    }

    function formatTime(date) {
        return [date.getHours(), date.getMinutes(), date.getSeconds()]
            .map(value => String(value).padStart(2, '0'))
            .join(':');
    }

    function getMetricGroup(key) {
        if (/^PV1(?:Voltage|InputCurrent|InputPower|Power)$/.test(key)) return 'string1';
        if (/^PV2(?:Voltage|InputCurrent|InputPower|Power)$/.test(key)) return 'string2';
        if (/^(?:InverterTemperature|TemperatureInsideIPM|BoostTemperature|InverterBoostTemperature)$/.test(key)) {
            return 'temperature';
        }
        if (key === 'InputPower' || key === 'OutputPower') return 'power';
        if (key === 'GridFrequency' || /^L[123]ThreePhaseGrid(?:Voltage|OutputCurrent)$/.test(key)) {
            return 'grid';
        }
        if (key === 'TodayGenerateEnergy' || key === 'TotalGenerateEnergy') return 'energy';
        return 'other';
    }

    function getMetricDisplayName(key, groupKey) {
        if (groupKey === 'string1' || groupKey === 'string2') {
            return key.replace(/^PV[12]/, '').replace(/^Input/, '');
        }
        if (groupKey === 'temperature') {
            return key.replace(/Temperature/g, '').replace('InsideIPM', 'Inside IPM');
        }
        if (groupKey === 'power') {
            return key === 'InputPower' ? 'DC Input' : 'AC Output';
        }
        if (groupKey === 'grid') {
            return key
                .replace(/^(L[123])ThreePhaseGridVoltage$/, '$1Voltage')
                .replace(/^(L[123])ThreePhaseGridOutputCurrent$/, '$1Current')
                .replace(/^(L[123])(Voltage|Current)$/, '$1 $2')
                .replace(/Grid/g, '');
        }
        if (groupKey === 'energy') {
            return key === 'TodayGenerateEnergy' ? 'Today' : 'Total';
        }
        if (groupKey === 'other') {
            if (key === 'InverterStatus') return 'Inverter Status';
            if (key === 'ActivePowerRate') return 'Active Power Rate';
        }
        return key;
    }

    function getMetricCard(key) {
        let elements = metricElements.get(key);
        if (elements) return elements;

        const groupKey = getMetricGroup(key);
        const card = document.createElement('article');
        card.className = 'metric-card';

        const name = document.createElement('a');
        name.className = 'metric-name';
        name.href = '/value/' + encodeURIComponent(key);
        name.textContent = getMetricDisplayName(key, groupKey);

        const reading = document.createElement('div');
        reading.className = 'metric-reading';

        const value = document.createElement('strong');
        value.className = 'metric-value';

        const unit = document.createElement('span');
        unit.className = 'metric-unit';

        reading.append(value, unit);
        card.append(name, reading);
        const group = metricGroups.get(groupKey);
        group.group.hidden = false;
        group.readings.appendChild(card);

        elements = { value, unit };
        metricElements.set(key, elements);
        return elements;
    }

    function updateDashboard(payload) {
        const now = new Date();
        const timeLabel = formatTime(now);
        const plottedKeys = new Set();
        for (const [key, reading] of Object.entries(payload)) {
            if (!Array.isArray(reading)) continue;
            if (key.toLowerCase() === 'hostname') continue;
            if (key === 'PowerHistory' || key === 'PowerHistoryNow') continue;

            const [value, unit, shouldPlot] = reading;
            const elements = getMetricCard(key);
            elements.value.textContent = value == null ? '—' : String(value);
            elements.unit.textContent = unit || '';
            if (shouldPlot && key !== 'InverterTemperature') plottedKeys.add(key);
        }

        if (Array.isArray(payload.PowerHistory) &&
            Array.isArray(payload.PowerHistoryNow)) {
            chartData.labels = [];
            chartTimestamps.length = 0;
            chartData.datasets = [];
            chartDatasets.clear();

            const dcDataset = {
                label: 'DC Input',
                data: [],
                borderColor: chartColors[0],
                backgroundColor: 'transparent',
                borderWidth: 2,
                pointRadius: 0,
                tension: 0.32,
                spanGaps: true
            };
            const acDataset = {
                label: 'AC Output',
                data: [],
                borderColor: chartColors[1],
                backgroundColor: 'transparent',
                borderWidth: 2,
                pointRadius: 0,
                tension: 0.32,
                spanGaps: true
            };

            const firmwareNow = Number(payload.PowerHistoryNow[0]);
            for (const sample of payload.PowerHistory) {
                if (!Array.isArray(sample) || sample.length < 3) continue;
                const firmwareTimestamp = Number(sample[0]);
                let ageMs = firmwareNow - firmwareTimestamp;
                if (ageMs < 0) ageMs += 0x100000000;
                if (!Number.isFinite(ageMs) || ageMs < 0 ||
                    ageMs > historyDurationMs) continue;

                const sampleTime = now.getTime() - ageMs;
                chartTimestamps.push(sampleTime);
                chartData.labels.push(formatTime(new Date(sampleTime)));

                const dcValue = Number(sample[1]);
                const acValue = Number(sample[2]);
                dcDataset.data.push(Number.isFinite(dcValue) ? dcValue : null);
                acDataset.data.push(Number.isFinite(acValue) ? acValue : null);
            }

            if (chartData.labels.length > 0) {
                chartData.datasets.push(dcDataset, acDataset);
                chartDatasets.set('InputPower', dcDataset);
                chartDatasets.set('OutputPower', acDataset);
            }
        } else {
            chartData.labels.push(timeLabel);
            chartTimestamps.push(now.getTime());

            for (const key of plottedKeys) {
                const reading = payload[key];
                if (!Array.isArray(reading)) continue;
                let dataset = chartDatasets.get(key);
                if (!dataset) {
                    dataset = {
                        label: key === 'InputPower'
                            ? 'DC Input'
                            : key === 'OutputPower'
                                ? 'AC Output'
                                : key,
                        data: Array(chartData.labels.length - 1).fill(null),
                        borderColor: chartColors[chartData.datasets.length % chartColors.length],
                        backgroundColor: 'transparent',
                        borderWidth: 2,
                        pointRadius: 0,
                        tension: 0.32,
                        spanGaps: true
                    };
                    chartDatasets.set(key, dataset);
                    chartData.datasets.push(dataset);
                }
                const numericValue = Number(reading[0]);
                dataset.data.push(Number.isFinite(numericValue) ? numericValue : null);
            }

            for (const [key, dataset] of chartDatasets) {
                if (!plottedKeys.has(key)) dataset.data.push(null);
            }

            while (chartTimestamps.length > 0 &&
                   chartTimestamps[0] < now.getTime() - historyDurationMs) {
                chartTimestamps.shift();
                chartData.labels.shift();
                for (const dataset of chartData.datasets) dataset.data.shift();
            }
        }

        const emptyState = document.getElementById('emptyState');
        if (emptyState) emptyState.remove();
        if (chart) chart.update('none');

        setConnectionState('online', 'Connected');
        document.getElementById('lastUpdated').textContent =
            'Last updated ' + now.toLocaleTimeString();
    }

    async function refreshDashboard() {
        try {
            const response = await fetch('./uiStatus', { cache: 'no-store' });
            if (!response.ok) {
                throw new Error('Status request failed with HTTP ' + response.status);
            }
            const payload = await response.json();
            if (payload === null || typeof payload !== 'object' || Array.isArray(payload)) {
                throw new Error('Status response has an unexpected format');
            }
            updateDashboard(payload);
        } catch (error) {
            setConnectionState('offline', 'Connection issue');
            document.getElementById('lastUpdated').textContent = 'Retrying in 5 seconds';
            console.error('Unable to refresh inverter readings:', error);
        } finally {
            window.setTimeout(refreshDashboard, 5000);
        }
    }

    refreshDashboard();
</script>
</body>
</html>
)=====";

const char SendPostSite_page[] PROGMEM = R"=====(
<!DOCTYPE HTML><html>
<!-- Rui Santos - Complete project details at https://RandomNerdTutorials.com

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files.
The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software. -->
<head>
  <meta charset='utf-8'>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Growatt Inverter</title>
</head>
<body>
  <h2>Growatt Post Communication Modbus</h2>
  <form action="/postCommunicationModbus_p" method="POST">
    <input type="text" name="reg" placeholder="Register ID"></br>
    <input type="text" name="val" placeholder="Input Value (16bit only!)"></br>
    <select name="type">
      <option value="16b" selected>16b</option>
      <option value="32b">32b</option>
    </select></br>
    <select name="operation">
      <option value="R" selected>Read</option>
      <option value="W">Write</option>
    </select></br>
    <select name="registerType">
      <option value="I" selected>Input Register</option>
      <option value="H">Holding Register</option>
    </select></br>
    <input type="submit" value="go">
  </form>
  <a href=".">back</a>
</body>
</html>
)=====";
