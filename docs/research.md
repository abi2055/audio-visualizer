## Fourier Transform Intuition 
The Fourier transform is a tool for decomposing a complex wave/signal into simples sinusoids in the form you probably learned in highschool: A·cos(2πft + φ). These deconstructed "simpler" waves can be added together to make the original wave. This works because any reasonable signal can be expressed as different waves of different amplitudes, frequencies and phases. In actual practice, signals need to satisfy certain conditions for the fourier transform to be effective, but thats's out of scope for now. 

## Sampling and Aliasing 
sound is air pressure. In order for a microphone to capture that sound it represents it as a voltage, a computer cant record a continous wave and instead records small instants over time.

### Sample: 
one measurement, a float to represent the sound at that instance

### sample rate (fs): 
how many measurements per second. A rate of 48000 Hz is one reading every 1/48000s = 0.02ms 

### sample index / time : 
t = n / fs (the same calculation above)

### Turning a sine wave into samples: 
a continous sine wave or tone in the form x(t) = sin(2πft) -> x[n] = sin(2πfn/fs)

### One Rule: Nyquist
To capture a frequency, you need at least 2 samples per cycle which makes logical sense since how do you even describe the sound with only 1. You need a sample roughly at the peak and trough. So that means the highest frequency you can represent is f_max = fs / 2

### Aliasing
Aliasing is the phenomena when the frequency goes above that max (fs/2). That sound doesnt dissapear. This is not wanted needless to say, makes the sound sci fi. The samples line up with a lower fake frequency instead:

f_alias = |f - fs * round(f / fs)| 

### relation to audio viz: Port Audio
PortAudio gives you *buffers*. I won't get samples one at a time, I'll get it in chunks of N samples per call: duration = N / fs

Example: N = 1024 samples, 48 Khz gives use 1024 / 48 = 21ms -> 47s, you would get 47 samples per chunk per second 

## Complex Numbers (Review)
A simple number can describe how big something is. When the FFT (fourier transform) looks at a frequency in the audio, it needs two things: how strong that frequency is as well as where it is in the cycle (the phase). A complex number is just an easy way to connect those two packing into one number. 

### How it looks
A *complex number* is written as: z = a + b*i 
- a is the real part and b is the imaginary part
- i is defined as i^2 = -1

Imagine a and b as a coordinate. As an arrow on a 2D plane, from the origin to the point (a,b). The horizontal (x or a) axis is real, and the (y or b) is imaginary. 

*magnitude of the arrow*: |z| = sqrt(a^2 + b^2)

for example - 3 + 4i is 9 + 15 = sqrt(25) = 5

*phase (angle) - which way the arrow points*: θ = a*tan2(b, a) = 53 degrees (for the above example)

### Euler's formula: arrows as angles
An arrow of length 1 at angle θ can be wrriten as: e^(iθ) = cos(θ) + i*sin(θ)

and z = r * e^(iθ)

### connecting to sound 
Let θ grow with time: e^(i·2π·f·t) - This represents an arrow spinning in a circle, f times per second

If you only take that arrows horizontal position. That shadow traces out cos(2πft), a sine wave. So a sine wave is pretty much just a spinning arrow. That's why fft speaks in complex numbers. 

### Math Hint
when you multiple two complex numbers
- the magnitudes multiple 
- the angles add up
- (r₁·e^(iθ₁)) · (r₂·e^(iθ₂)) = (r₁·r₂) · e^(i(θ₁+θ₂))

This is the big trick inside the DFT: to test whether your signal contains frequency f, multiply it by an arrow spinning backwards at f, then add it up.
- if f is in the signal, they cancel out. The arrows combine providing a bigger magnitude
- if f is not in the signal, the magnitude ends up being near 0

## Discrete Fourier Transform (DFT)

We have a N sized buffer of the sound's shape over time. The DFT turns that into how much of each frequency is in it. Providing the buffer to a DFT, outputs a list of frequency "bins", each holding a complex number and the number's magnitude tells you how strong that frequency is.

### The formula
![alt text](image.png)

Piece by piece:
- x(n): the samples. n is the sample number (0, 1, 2 .. N-1)
- k: which frequency being tested. It's the "bin" number
- j: or i, its the complex number but not to get it confused with current i
- e^(-j2πkn/N): the spinning arrow coming from complex numbers
- Σ: add everything up
- X(k): the answer for "bin"/frequency k, one complex number

In plain English it would sound like: for each frequency k, multiply every sample by the backwards-spinning arrow, then add the results. Basically this would give me what cancels out, thereby proving whats in the sound.

Example with N = 4:

signal: x = [1, 0, -1, 0]. This is a cosine wave. 
*Reminder:* a buffer is a smaller handful of samples from a continous sample taken from the microphone 

so in the example, exactly 1 cycle inside the buffer with the 4 discrete values.

Test k = 1. The arrow at each step is [1, -j, -1, j], a quarter-turn backwards each samples -> 1·1 + 0·(-j) + (-1)·(-1) + 0·j = 2. Big, so the frequency is there.

Test k = 0. The arrow is [1, 1, 1, 1], so the arrow doesn't spin at all -> 1 + 0 − 1 + 0 = 0. Nothing there. (Bin 0 measures the "average level," also called DC.)

Test k = 2. The arrow is [1, -1, 1, -1] -> 1 + 0 − 1 + 0 = 0. Nothing there

Test k = 3 -> The result is 2 again

### The results
- Bin means the real frequency
- k does not mean hz, it means k number of cycles in the buffer, but that can be converted to hz
- X(k) is how much of that frequency is present in the sound

### k to hz
f = k * fs / N
Example: fs = 48000, N = 1024, for bin k = 1 -> ~47 Hz, then bin k = 2 -> ~94Hz, so each bin is ~47Hz apart 

This concept is frequency resolution which would need to be tuned. A bigger N gives finer detail but a longer buffer, which means more delay. 

### We only care about half the bins
For real audio, bins of N/2 (N being the number of samples) are a mirror of the ones below. Thats why k = 3 is the same as k = 1 in the example. Bins from 0 to N/2 are the only ones needed and bin N/2 sits exactly at fs/2, which is the Nyquist limit. 

## Cant directly use a complex number
Each bin is a complex number, for the visualizer I need:
- maginitude = |X(k)| 
- To get back the original waves amplitude, I just need to multiply by 2/N on k
- the phase says where in the cycle the wave started

## Spectral Leakage and Windowing 

### The problem 
The DFT pretends that the buffer repeats cleanly forever, stitched end to end
- If the buffer holds a whole number of cycles like [1, 0, -1, 0] which is 1 full cycle, the ends connect smoothly to the start, to create a clean sound
- If the buffer holds a partial cycle like 1.5 cycles, the end won't match up with the start. There's a sudden jump where the copies meet. 

A sudden jump would sound like a click and the DFT would pick that up. A click contains alot of frequencies that arent apart of the actual sound. That fake energy spreading into other bins is the leakage. 

*Real music almost never fits the buffer perfectly, so every frame leaks unless you fix it*

An example of this (N = 4, 1.5 cycles)
signal: x [1, -0.707, 0, 0.707]. That's the cosine that does 1.5 cycles in the buffer, so its true frequency is between bin 1 and bin 2
- k = 0 -> 1 (fake)
- k = 1 -> 1.73
- k = 2 -> 1

There's leakage. Compared to the 1 cycle example above, which had one clean bin. Here the energy is smeared across every bin. 

### The Solution
Before the DFT, you multiply the buffer by a window - a curve that is 0 at the edges and 1 in the middle. If both ends fade to 0, there will be no jump between cycles. 

#### Hann Window 
w[n] = 0.5 * (1 - cos(2(pi)*n / (N -1)))

visualized its a bell curve, 0 on the edges and 1 in the middle 

you use it by just multiplying each sample by it:
windowed[n] = x[n] * w[n]

Not using a window, image a rectangle, the sound just cuts to 0 at the endpoint

#### No Hann
![alt text](image-1.png)

#### Hann
![alt text](image-2.png)

### The cost
1. The peak wave gets a little wider. A pure tone now spills into its bin plus its neighbours on each side. It won't be noticeable in the visualizer 
2. The signal gets faded out, so the magnitudes shrink by about half which makes sense since the average is 0.5 across all points. Fixed by dividing by the window's sum instead of N. 

A = 2 * |X(k)| / (sum of all w[n]) -> for Hann, that sum is about N/2

*In summary, I'm trading some sharpness for a lot less noise*

## Decibals

### There's a problem 
The Hann output for 1000 Hz looks like:
| Bin  | Amplitude     | Bar Height |
|-------|:--------:|------:|
| 21  | 0.93   | 93% tall    |
| 19  | 0.027 | 3% tall    |
| 30  | 0.0004 | 0% tall    |

Real music has "quiet" hi-hats and "loud" kick drum at the same time, so the quiet sounds would be invisible (0%, 3%)

Actual ears hear ratios. Something 10x quieter doesnt sound 10x quieter, its more like just a step down. So you need a way to scale these sounds equally with their true loudness in reference to human listening. 

### The Formula for that
dB = 20 * log10(A)

a log scale like this is basically magnitude of an earthquake, "how many 10x's is this" and multiplying by 20 is the convention for audio 

| Amplitude | dB |
|-------|:--------:|
| 1.0  | 0 dB   |
| 0.1  | -20 dB |
| 0.01  | -40 dB |
| 0.001  | -60 dB |

So every 10x quieter = 20 dB lower. (Halving the amplitude is about -6 dB)

*Two Notes*
- 0 dB is the max, not silence and verything quieter is negative. This is because samples would max out 1.0.
- log10(0) = -(inf), so a perfectly silent bin would break the math but I can just add a tiny number to it: log10(A + 1e-12)

### from dB to bar height
Need to pick a floor value, so just the quitest value we would want to show, like -80 dB. Anything below it is a bar height of 0. Then the range would stretch from -80 to 0 dB onto bar heights 0 to 1.

height = (dB - floor) / (0 - floor)

| Bin  | Amplitude     | dB | Bar Height
|-------|:--------:|------:|------:|
| 21  | 0.93   | -0.6    | 0.99      |
| 19  | 0.027 | -31.5    | 0.61       |
| 30  | 0.0004 | -68    | 0.15     |
| 5  | 0.0004 | -80    | 0       |

The quiet stuff would show up as smaller bars instead of dissapearing 

The floor is basically a knob that can be played with. Setting it higher would make background noise dissapear, but quiet detail goes too. Setting it lower would show more details, but more noise flickers.

## Log Frequency Bands

The bins that are set uo dont match what humans hear. Each bin is spaced 47Hz apart (fs = 48000, N = 1024)

Bin 1: 47Hz
Bin 2: 94Hz
Bin 3: 141Hz
...

The one thing about human ears is that we hear rations. We hear it by doubling. So going from 100 to 200 Hz sounds like the same jump as 1000 to 2000 Hz. A doubling is called an *Ocatave*

This is a good analogy. A piano has the same 12 keys, even though the high octaves cover way more Hz than the low ones. 

In the real world, count how many bins land in each ocatave: 

| Octave | What lives there | Bins
|-------|:--------:|------:|
| 20-40Hz  | deep bass   | 0    |
| 80-160Hz | kick drum | ~2    |
| 640-1280Hz  | vocals | ~14    |
| 10240-20480Hz | cymbals, hiss | ~218    |

From an audio viz stand point, if we were to do draw one bar per bin, more than half the screen would just be cymbals. The rest of the sound would be crammed into a sliver on the left side of the screen.

### The fix to that 
Instead of one bar per bin, we would make 30 total bars, where each bar would cover a range that's a fixed amount bigger than the one before. Low bars would cover a few Hz, and high bars cover thousands of Hz. This would make it so each bar ends up covering the same musical width.

The formula to get the edge of each bar:
edge_i = fMin * (fMax / fMin)^(i / B)

So what that means in plain english is that you would start at fMin, and every edge is the previous times the same number over and over again

This would make low bars narrow, and high bars would swallow a bunch of bins. Which is what we want for human hearing. 

Turning the many bins into one bar:
For each bar, looking at all the bins inside its range and taking the biggest one. That would become the bar's amplitude.

### What to do with emty bass bars
Bar 0 (20-25 Hz) has no bins, because bins are 47hz apart in this scenario and thats a small 5hz gap. A small N (samples) means less fine bins.

Fixes:
1. A Bigger sample size N: N = 4096 makes bins 11.7 Hz apart, so the bass bars exist. The cost would be a slower response.
2. Start at 40Hz instead of 20Hz. Not much going on below 20Hz. 
3. Using the nearest bin for ay bar that's still empty

### Hz -> Bin formula
DFT formula flipped: k = f * N / fs
Use: when you want to find the nearest usable bin, the output is the bin number (rounded up for my specific case) 

## Smoothing
New problem, theres flicker. At every frame, the fft takes a new snapshot of the sound. But music changes very fast and there's going to be a bit a noise causing the bar's height to jump around from frame to frame. If we draw the raw heighte, the bars flicker and jitter. 

### The fix would be to blend the old and new bars
Each frame, we would move the bar part way through the next, for some overlap essentially 

new_height = α · old height + (1 − α) · this frame's reading

α is a number between 0 and 1. It means "how much of the old height to keep"
- α = 0.8 means 80% of the old height and 20% of the new reading. That's smooth and slow.
- α = 0 -> no smoothing, flicker unchanged
- α = 1 -> very slow and laggy, slow transitions

This is called an *exponential moving average*

Example: a bar sitting at 0 gets hit by a loud sound (reading = 1), with α - 0.8

| Frame | Calculation | Height
|-------|:--------:|------:|
| 0  | starting point   | 0    |
| 1 | 0.8 × 0 (from before) + 0.2 × 1 | 0.20   |
| 2  | 0.8 × 0.20 + 0.2 × 1 | 0.36    |
| 3 | 	0.8 × 0.36 + 0.2 × 1 | 0.49    |
| 4 | 	0.8 × 0.49 + 0.2 × 1 | 0.59    |

The result is that the bar would glide up smoothly instead of snapping.

### We want a rist fast, fall slow action (attack and release)
one α for both the rise and the fall feels bad, becasue the kick drum hits late. The trick that would make a visualizer good is a different α for each direction:
- Attack (rising action): small α like 0.3, so the bar jumps up quickly and hits land on time 
- Release (falling action): big α like 0.9, so the bar drifts down slowly 

### Now it needs to look the same on every computer 
α is applied once per frame that is captured. A 144 fps monitor applies it 144 times per second, while the a rasberry pi display at 30 fps applies it 30 times. So the same α would look much smoother on the faster monitor. The fix would be to calculate α from the time since the last frame:

α = exp(−dt / τ)
- dt = seconds since the last frame (about 0.0167 at 60fps)
- τ = the smoothing time in seconds, roughly "how long until the bar is about two-thirds of the way to the new reading"

τ gets picked once, in seconds, and the bars behave the same on any screen. problem solved.

Example:
- attack τ = 0.02s -> α ~ 0.43
- release τ = 0.30s -> α ~ 0.95

And the number that gets the smoothing is the final bar height, the 0 to 1 number. Thats what's displayed on screen so thats what gets the smoothing.




