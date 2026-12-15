%Porta il rover a una posizione target controllando i due motori tramite T1 e T2
%Lo script usa la localizzazione da webcam (come nello script MathWorks originale)
%per chiudere l'anello di controllo su distanza e heading.
%
%  T1 (porta 25000) -> comando motore SINISTRO
%  T2 (porta 25001) -> comando motore DESTRO
%
%Il modello sul rover deve leggere un double su ciascuna porta e usarlo come
%comando (es. PWM con segno) per il motore corrispondente.

%% Step 1: Prepare the MATLAB Workspace
clear;
close all;
clc;
load color.mat;
load orthoCalibrationData.mat;
load offsetCalibrationRover.mat;

%% Step 2: Arena dimensions and conversion factor
arenaHeight = 50;   % [cm]
arenaWidth  = 70;   % [cm]

arenaWidthPx  = max(newCorners(:,1)) - min(newCorners(:,1));
arenaHeightPx = max(newCorners(:,2)) - min(newCorners(:,2));
cmsPerPxHeight = arenaHeight/arenaHeightPx;
cmsPerPxWidth  = arenaWidth/arenaWidthPx;
cmsPerPx = [cmsPerPxWidth, cmsPerPxHeight];

%% Step 2b: TARGET e parametri del controllo
% ---- POSIZIONE FINALE DA RAGGIUNGERE (in cm, stesso sistema di getLocation) ----
targetX = 50;        % [cm]
targetY = 30;        % [cm]
targetHeading = 0; % [gradi] heading finale desiderato; NaN = non importa

% Tolleranze
tolDist    = 3;      % [cm]    distanza dal target considerata "arrivato"
tolHeading = 8;      % [gradi] errore di heading finale accettabile

% Guadagni del controllore (proporzionale)
Kv = 80;              % comando di avanzamento per cm di distanza
Kw = 80;              % comando di rotazione per grado di errore

% Comando minimo per vincere l'attrito (0 per disattivare)
cmdMin      = 60;
angRuotaSulPosto = 45; % [gradi] oltre questo errore il rover ruota sul posto

% Durata di ogni comando (20 fwrite ~ 1 s come nell'originale)
nCicli = 6;          % ~0.3 s, poi nuova foto e nuova correzione
maxIter = 300;       % sicurezza: numero massimo di iterazioni

% Convenzioni (da verificare sul tuo setup)
segnoY         = 1;  % metti -1 se Y in cm cresce verso il basso dell'immagine
segnoRotazione = 1;  % metti -1 se il rover corregge l'heading al contrario
invertiSx      = 1;  % metti -1 se il motore sinistro gira al contrario
invertiDx      = -1;  % metti -1 se il motore destro gira al contrario

wrapAngle = @(a) mod(a + 180, 360) - 180;

%% Step 3: Initialize the webcam
cam = webcam('Iriun Webcam');
preview(cam);
response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
while ~strcmpi(response,'yes')
    response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
    clc;
end
closePreview(cam);

%% Step 4: Connect to the rover (T1 = sinistro, T2 = destro)
T1 = tcpclient('10.41.156.146',25000);
T2 = tcpclient('10.41.156.146',25001);

%% Step 5: Control loop
storiaPos  = [];
storiaDist = [];
storiaErrH = [];
fase = 1;   % 1 = raggiungi la posizione, 2 = allinea l'heading finale

for iter = 1:maxIter
    % --- Localizzazione ---
    im = snapshot(cam);
    orthoViewRover = im2orthoview(im, tform, outputView, outputSize);
    [discCenterX, discCenterY, headingCurrent] = roverPosAng(orthoViewRover, P);
    [cmRover(1), cmRover(2)] = getLocation(discCenterX, discCenterY, newCorners, ...
        horzOffsetRange, verticalOffsetRange, arenaHeight, cmsPerPx);

    % --- Errori ---
    dx = targetX - cmRover(1);
    dy = targetY - cmRover(2);
    dist = hypot(dx, dy);

    if fase == 1
        headingVersoTarget = atan2d(segnoY*dy, dx);
        errHeading = wrapAngle(headingVersoTarget - headingCurrent);
    else
        errHeading = wrapAngle(targetHeading - headingCurrent);
    end

    storiaPos(end+1,:) = cmRover;     %#ok<SAGROW>
    storiaDist(end+1)  = dist;        %#ok<SAGROW>
    storiaErrH(end+1)  = errHeading;  %#ok<SAGROW>

    fprintf('It %3d | Pos (%.1f, %.1f) cm | dist %.1f cm | heading %.1f | err heading %.1f\n', ...
        iter, cmRover(1), cmRover(2), dist, headingCurrent, errHeading);

    % --- Logica di arrivo ---
    if fase == 1 && dist < tolDist
        if isnan(targetHeading)
            break;               % arrivato, heading finale libero
        else
            fase = 2;            % passa all'allineamento finale
            continue;
        end
    end
    if fase == 2 && abs(errHeading) < tolHeading
        break;                   % arrivato e allineato
    end

    % --- Legge di controllo (differenziale) ---
    w = Kw * segnoRotazione * errHeading;
    if fase == 1 && abs(errHeading) < angRuotaSulPosto
        % avanza, rallentando quando l'errore di heading cresce
        v = Kv * dist * cosd(errHeading);
    else
        v = 0;                   % ruota sul posto
    end

    cmdSx = v - w;
    cmdDx = v + w;

    % Zona morta: porta i comandi piccoli ma non nulli al minimo utile
    if cmdMin > 0
        if abs(cmdSx) > 1 && abs(cmdSx) < cmdMin, cmdSx = sign(cmdSx)*cmdMin; end
        if abs(cmdDx) > 1 && abs(cmdDx) < cmdMin, cmdDx = sign(cmdDx)*cmdMin; end
    end

    % --- Invio dei comandi a T1 e T2 ---
    inviaComandi(T1, T2, invertiSx*cmdSx, invertiDx*cmdDx, nCicli);
end

%% Step 6: Stop
inviaComandi(T1, T2, 0, 0, 5);

if iter == maxIter
    disp('ATTENZIONE: numero massimo di iterazioni raggiunto, target non raggiunto.');
else
    fprintf('\nTarget raggiunto in %d iterazioni.\n', iter);
end
fprintf('Errore finale di posizione: %.2f cm\n', storiaDist(end));
fprintf('Errore finale di heading:   %.2f gradi\n', storiaErrH(end));

%% Step 7: Grafici
figure;
subplot(1,2,1);
plot(storiaPos(:,1), storiaPos(:,2), '-o'); hold on;
plot(targetX, targetY, 'rx', 'MarkerSize', 14, 'LineWidth', 2);
axis equal; grid on;
xlabel('X [cm]'); ylabel('Y [cm]'); title('Traiettoria del rover');
legend('Rover', 'Target');

subplot(2,2,2);
plot(storiaDist, '-o'); grid on; yline(tolDist, '--r');
ylabel('Distanza [cm]'); title('Errore di posizione');

subplot(2,2,4);
plot(storiaErrH, '-o'); grid on;
yline(tolHeading, '--r'); yline(-tolHeading, '--r');
ylabel('Errore heading [gradi]'); xlabel('Iterazione');

%% Funzione locale: scrive i comandi sulle due porte
function inviaComandi(T1, T2, cmdSx, cmdDx, nCicli)
    fopen(T1); fopen(T2);
    for k = 1:nCicli
        fwrite(T1, cmdSx, 'double');
        fwrite(T2, cmdDx, 'double');
    end
    fclose(T1); fclose(T2);
end
%Copyright 2018 - 2020 The MathWorks, Inc. (parti di localizzazione)