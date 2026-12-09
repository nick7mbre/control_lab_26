clear; clear functions;
close all;
clc;

%% Dopo la calibrazione carichiamo tutti i dati necessari nel workspace
load color.mat;
load orthoCalibrationData.mat;
load offsetCalibrationRover.mat;
load offsetCalibrationTarget.mat;
dati_m1 = load("motorResponse_M1.mat");
speedMono_M1 = dati_m1.speedMono;
PWM_M1 =dati_m1.PWMcmdMono;
dati_m2 = load("motorResponse_M2.mat");
speedMono_M2 = dati_m1.speedMono;
PWM_M2 =dati_m1.PWMcmdMono;
speedMono_M1(28)=281;
speedMono_M2(28)=281;


%% Scrittura dei parametri
r = 4.5;
L=8.5;


%% Step 2: Dimensioni arena e fattore di conversione
arenaHeight = 42;
arenaWidth  = 59.4;
arenaWidthPx  = max(newCorners(:,1)) - min(newCorners(:,1));
arenaHeightPx = max(newCorners(:,2)) - min(newCorners(:,2));
cmsPerPxHeight = arenaHeight/arenaHeightPx;
cmsPerPxWidth  = arenaWidth/arenaWidthPx;
cmsPerPx = [cmsPerPxWidth, cmsPerPxHeight];


%% Step 3: Acquisizione immagine per condizioni iniziali
if useSavedFrame
    load frameBuono.mat im;
else
    cam = webcam('Iriun Webcam');
    preview(cam);
    response = 'no';
    while ~strcmpi(response,'yes')
        response = input('Once you can see the entire arena and the rover in the preview, please enter "yes": \n','s');
        clc;
    end
    closePreview(cam);

    % Scarta alcuni frame: esposizione e bilanciamento del bianco si assestano
    for k = 1:10
        snapshot(cam);
        pause(0.1);
    end
    % Se la camera li espone, blocca i parametri automatici (vedi proprieta' di "cam"):
    % cam.ExposureMode = 'manual'; cam.WhiteBalanceMode = 'manual';

    im = snapshot(cam);
    clear cam;   % rilascia la webcam
end

if saveThisFrame
    save('frameBuono.mat','im');
end


%% Calcolo del riferimento (posizionamento del target)
[targetCenterX, targetCenterY] = targetPos(imNoRover, newCorners);
[cmTarget(1), cmTarget(2)] = getLocation(targetCenterX, targetCenterY, newCorners,...
    horzOffsetRangeTarget, verticalOffsetRangeTarget, arenaHeight, cmsPerPx);




