'use client';

import { useEffect, useState } from 'react';
import {
  Chart as ChartJS,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
} from 'chart.js';
import { Line } from 'react-chartjs-2';

ChartJS.register(
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend
);

interface CarDataPoint {
  timestamp: string;
  speed: number;
  acceleration: number;
  rpm: number;
  temperature: number;
  latitude: number;
  longitude: number;
}

interface RunDetailsProps {
  runId: string;
}

export default function RunDetails({ runId }: RunDetailsProps) {
  const [data, setData] = useState<CarDataPoint[]>([]);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    const fetchRunData = async () => {
      try {
        const response = await fetch(`/api/runs/${runId}`);
        const runData = await response.json();
        setData(runData);
      } catch (error) {
        console.error('Error fetching run data:', error);
      } finally {
        setLoading(false);
      }
    };

    fetchRunData();
  }, [runId]);

  if (loading) {
    return <div>Loading run details...</div>;
  }

  const timestamps = data.map(d => new Date(d.timestamp).toLocaleTimeString());
  
  const speedData = {
    labels: timestamps,
    datasets: [
      {
        label: 'Speed (mph)',
        data: data.map(d => d.speed),
        borderColor: 'rgb(75, 192, 192)',
        tension: 0.1,
      },
    ],
  };

  const accelerationData = {
    labels: timestamps,
    datasets: [
      {
        label: 'Acceleration (m/s²)',
        data: data.map(d => d.acceleration),
        borderColor: 'rgb(255, 99, 132)',
        tension: 0.1,
      },
    ],
  };

  const rpmData = {
    labels: timestamps,
    datasets: [
      {
        label: 'RPM',
        data: data.map(d => d.rpm),
        borderColor: 'rgb(53, 162, 235)',
        tension: 0.1,
      },
    ],
  };

  const temperatureData = {
    labels: timestamps,
    datasets: [
      {
        label: 'Temperature (°C)',
        data: data.map(d => d.temperature),
        borderColor: 'rgb(255, 159, 64)',
        tension: 0.1,
      },
    ],
  };

  const chartOptions = {
    responsive: true,
    plugins: {
      legend: {
        position: 'top' as const,
      },
      title: {
        display: true,
        text: 'Run Data Visualization',
      },
    },
  };

  return (
    <div className="space-y-8">
      <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
        <div className="bg-white p-4 rounded-lg shadow">
          <h3 className="text-lg font-semibold mb-4">Speed Over Time</h3>
          <Line options={chartOptions} data={speedData} />
        </div>
        <div className="bg-white p-4 rounded-lg shadow">
          <h3 className="text-lg font-semibold mb-4">Acceleration Over Time</h3>
          <Line options={chartOptions} data={accelerationData} />
        </div>
        <div className="bg-white p-4 rounded-lg shadow">
          <h3 className="text-lg font-semibold mb-4">RPM Over Time</h3>
          <Line options={chartOptions} data={rpmData} />
        </div>
        <div className="bg-white p-4 rounded-lg shadow">
          <h3 className="text-lg font-semibold mb-4">Temperature Over Time</h3>
          <Line options={chartOptions} data={temperatureData} />
        </div>
      </div>
      
      <div className="bg-white p-4 rounded-lg shadow">
        <h3 className="text-lg font-semibold mb-4">Run Statistics</h3>
        <div className="grid grid-cols-2 md:grid-cols-4 gap-4">
          <div>
            <p className="text-sm text-gray-500">Max Speed</p>
            <p className="text-xl font-bold">{Math.max(...data.map(d => d.speed)).toFixed(1)} mph</p>
          </div>
          <div>
            <p className="text-sm text-gray-500">Max Acceleration</p>
            <p className="text-xl font-bold">{Math.max(...data.map(d => d.acceleration)).toFixed(1)} m/s²</p>
          </div>
          <div>
            <p className="text-sm text-gray-500">Max RPM</p>
            <p className="text-xl font-bold">{Math.max(...data.map(d => d.rpm))}</p>
          </div>
          <div>
            <p className="text-sm text-gray-500">Max Temperature</p>
            <p className="text-xl font-bold">{Math.max(...data.map(d => d.temperature)).toFixed(1)}°C</p>
          </div>
        </div>
      </div>
    </div>
  );
} 