'use client';

import { useEffect, useState } from 'react';
import Link from 'next/link';

interface Run {
  runId: string;
  timestamp: string;
  duration: number;
  maxSpeed: number;
  maxAcceleration: number;
}

export default function RunList() {
  const [runs, setRuns] = useState<Run[]>([]);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    const fetchRuns = async () => {
      try {
        const response = await fetch('/api/runs');
        const data = await response.json();
        setRuns(data);
      } catch (error) {
        console.error('Error fetching runs:', error);
      } finally {
        setLoading(false);
      }
    };

    fetchRuns();
  }, []);

  if (loading) {
    return <div>Loading runs...</div>;
  }

  return (
    <div className="overflow-x-auto">
      <table className="min-w-full divide-y divide-gray-200">
        <thead className="bg-gray-50">
          <tr>
            <th className="px-6 py-3 text-left text-xs font-medium text-gray-500 uppercase tracking-wider">
              Run ID
            </th>
            <th className="px-6 py-3 text-left text-xs font-medium text-gray-500 uppercase tracking-wider">
              Date
            </th>
            <th className="px-6 py-3 text-left text-xs font-medium text-gray-500 uppercase tracking-wider">
              Duration
            </th>
            <th className="px-6 py-3 text-left text-xs font-medium text-gray-500 uppercase tracking-wider">
              Max Speed
            </th>
            <th className="px-6 py-3 text-left text-xs font-medium text-gray-500 uppercase tracking-wider">
              Max Acceleration
            </th>
          </tr>
        </thead>
        <tbody className="bg-white divide-y divide-gray-200">
          {runs.map((run) => (
            <tr key={run.runId} className="hover:bg-gray-50">
              <td className="px-6 py-4 whitespace-nowrap">
                <Link href={`/runs/${run.runId}`} className="text-primary hover:text-primary-dark">
                  {run.runId}
                </Link>
              </td>
              <td className="px-6 py-4 whitespace-nowrap">
                {new Date(run.timestamp).toLocaleString()}
              </td>
              <td className="px-6 py-4 whitespace-nowrap">
                {Math.round(run.duration / 60)} minutes
              </td>
              <td className="px-6 py-4 whitespace-nowrap">
                {run.maxSpeed.toFixed(1)} mph
              </td>
              <td className="px-6 py-4 whitespace-nowrap">
                {run.maxAcceleration.toFixed(1)} m/s²
              </td>
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
} 