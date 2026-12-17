clc
close all

arduinoIP = '192.168.1.95';

%% Generazione caratteristica del motore
% 1. Create test data
maxPWM = 1.00;                         % maximum duty cycle
incrPWM = 0.05;                        % PWM increment
PWMcmdRaw = (-maxPWM:incrPWM:maxPWM)'; % column vector of duty cycles from -1 to 1

% 2. Create and initialize device objects
clear a carrier dcm enc                % Delete existing device objects

a = arduino(arduinoIP,'Nano33IoT');
carrier = motorCarrier(a);
dcm = dcmotor(carrier,'M1');           % Connect a DC motor at 'M1' port on the Arduino Nano Motor Carrier board
enc = rotaryEncoder(carrier,1);        % Connect the encoder of 'M1' at the encoder port 1 on the Arduino Nano Motor Carrier board
% 3-5. Call motor characterization function
[PWMcmdMono_m1,speedMono_m1] = myMotorFunction(PWMcmdRaw,dcm,enc,'motorResponse_M1');

dcm = dcmotor(carrier,'M2');           % Connect a DC motor at 'M1' port on the Arduino Nano Motor Carrier board


enc = rotaryEncoder(carrier,2);        % Connect the encoder of 'M1' at the encoder port 1 on the Arduino Nano Motor Carrier board

% 3-5. Call motor characterization function
[PWMcmdMono_m2,speedMono_m2] = myMotorFunction(PWMcmdRaw,dcm,enc,'motorResponse_M2');

% Chiude le figure vuote
figs = findall(0, 'Type', 'figure');
for k = 1:length(figs)
    if isempty(figs(k).Children)
        close(figs(k));
    end
end

% 6. Delete device objects
clear a carrier dcm enc