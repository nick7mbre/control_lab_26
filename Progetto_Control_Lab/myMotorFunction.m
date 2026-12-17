function[PWMcmdMono,speedMono] = myMotorFunction(PWMcmdRaw,dcm,enc,filename)

% 3. Measure raw motor speed for each PWM command
speedRaw = zeros(size(PWMcmdRaw));               % Preallocate vector for speed measurements

dcm.Speed = 0;
gearRatio = 100;                                 % As per the motor spec sheet, gear ratio equals 100:1

start(dcm)                                       % Turn on motor

for ii = 1:length(PWMcmdRaw)

    dcm.Speed = PWMcmdRaw(ii);
    pause(1)                                    % Wait for steady state

    speedRaw(ii) = readSpeed(enc)/gearRatio;    % read motor speed in rpm of the output shaft
end

stop(dcm)                                       % turn off motor
dcm.Speed = 0;

% 4. Post-process and save data
idx = diff(speedRaw) > 0;               % find indices where vector is increasing
speedMono = speedRaw(idx);              % Keep only increasing values of speed
PWMcmdMono = PWMcmdRaw(idx);            % Keep only corresponding PWM values

PWMcmdMono(speedMono == 0) = 0;         % enforce zero power for zero speed

save(filename,'PWMcmdMono','speedMono')% % save post-processed measurements

% 5. Graph raw and post-processed data
plot(PWMcmdRaw,speedRaw)   % raw speed measurements
hold on
plot(PWMcmdMono,speedMono) % non-monotonic measurements filtered out
title('100:1 Gearbox Motor Steady State Response')
xlabel('PWM Command')
ylabel('Measured Speed (rpm)')
legend('Raw Data','Monotonic Data')
figure();